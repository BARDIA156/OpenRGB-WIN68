#include "AulaHEPlugin.h"
#include "AulaKeymap.h"

#include <QColorDialog>
#include <QCoreApplication>
#include <QEventLoop>
#include <QImage>
#include <QMetaObject>
#include <QScrollArea>
#include <QVBoxLayout>
#include <chrono>

OpenRGBPluginInfo AulaHEPlugin::GetPluginInfo()
{
    OpenRGBPluginInfo info{};
    info.Name = "OpenRGB-WIN68";
    info.Description = "A OpenRGB Plugin That's Connect AULA WIN68 HE to OpenRGB Without OEM Software.";
    info.Version = "1.1.0";
    info.Commit = "Bardia Dehbozorgi";
    info.URL = "https://github.com/BARDIA156/OpenRGB-WIN68";
    // Keep the plugin control page out of Devices.  The physical keyboard is
    // represented by the virtual controller only, so OpenRGB no longer shows
    // a confusing second "AULA HE" tile beside the device.
    info.Icon = QImage(":/icons/openrgb-win68.png");
    info.TabIcon = QImage(":/icons/openrgb-win68.png");
    info.Location = OPENRGB_PLUGIN_LOCATION_SETTINGS;
    info.Label = "OpenRGB-WIN68";
    info.ProtocolVersion = OPENRGB_PLUGIN_API_VERSION;
    return info;
}

unsigned int AulaHEPlugin::GetPluginAPIVersion()
{
    return OPENRGB_PLUGIN_API_VERSION;
}

void AulaHEPlugin::Load(OpenRGBPluginAPIInterface* plugin_api_ptr)
{
    api_ = plugin_api_ptr;
    device_ = std::make_unique<AulaHEDevice>();
    hotplug_dispatch_ = std::make_unique<QObject>();
    watching_hotplug_ = hid_hotplug_register_callback(0x2E3C, 0xC365,
        HID_API_HOTPLUG_EVENT_DEVICE_LEFT, 0, OnHidEvent, this, &hotplug_handle_) == 0;
    connect(&reconnect_timer_, &QTimer::timeout, this, &AulaHEPlugin::PollConnection,
            Qt::UniqueConnection);
    reconnect_timer_.start(0);
    if(preview_timer_) preview_timer_->start(250);
}

int HID_API_CALL AulaHEPlugin::OnHidEvent(hid_hotplug_callback_handle, hid_device_info* info,
                                         hid_hotplug_event event, void* context)
{
    if(event != HID_API_HOTPLUG_EVENT_DEVICE_LEFT || !info || !info->path) return 0;
    auto* plugin = static_cast<AulaHEPlugin*>(context);
    QMetaObject::invokeMethod(plugin->hotplug_dispatch_.get(), [plugin, path = std::string(info->path)]() {
        plugin->device_->DisconnectPath(path);
    }, Qt::QueuedConnection);
    return 0;
}

void AulaHEPlugin::PollConnection()
{
    if(reconnect_timer_.interval() == 0) reconnect_timer_.setInterval(1000);
    device_->ReceiveLightingEvents();
    if(device_->IsConnected())
    {
        device_->RefreshControllerLighting();
        return;
    }
    if(!device_->Connect()) return;

    if(controller_)
    {
        device_->RefreshControllerLighting();
        return;
    }

    RGBController_Setup setup = device_->CreateControllerSetup();
    controller_ = api_->CreateVirtualRGBController(&setup);
    device_->AttachController(controller_);
    registration_ = std::async(std::launch::async, [this]() {
        api_->RegisterVirtualRGBController(controller_);
    });
}

QWidget* AulaHEPlugin::GetWidget()
{
    if(!widget_)
    {
        widget_ = new QWidget();
        auto* layout = new QVBoxLayout(widget_);
        status_ = new QLabel(device_ && device_->IsConnected()
                             ? "AULA WIN 68 HE connected"
                             : "Waiting for AULA WIN 68 HE to connect.", widget_);
        layout->addWidget(status_);
        layout->addWidget(new QLabel("Click a labeled key to pick its color. Select Direct in Devices for per-key lighting.", widget_));

        auto* scroll = new QScrollArea(widget_);
        scroll->setWidgetResizable(false);
        auto* board = new QWidget(scroll);
        board->setFixedSize(940, 330);
        key_buttons_.reserve(68);
        for(unsigned int i = 0; i < 68; ++i)
        {
            const AulaKey& key = AULA_KEYS[i];
            auto* button = new QPushButton(QString::fromUtf8(key.legend), board);
            button->setGeometry(8 + key.x * 3 / 2, 18 + key.y * 3 / 2,
                                key.width * 3 / 2, key.height * 3 / 2);
            QFont font = button->font();
            font.setPointSize(7);
            button->setFont(font);
            button->setToolTip(QString("%1 | key %2 | firmware index %3")
                                   .arg(QString::fromUtf8(key.name)).arg(i).arg(key.firmware_index));
            connect(button, &QPushButton::clicked, widget_, [this, i]() {
                if(!controller_) return;
                const RGBColor current = controller_->GetZoneColor(0, i);
                const QColor initial(RGBGetRValue(current), RGBGetGValue(current), RGBGetBValue(current));
                const QColor selected = QColorDialog::getColor(initial, widget_, QString::fromUtf8(AULA_KEYS[i].name));
                if(!selected.isValid()) return;
                controller_->SetActiveMode(0); // Direct
                controller_->SetColor(i, ToRGBColor(selected.red(), selected.green(), selected.blue()));
                controller_->UpdateSingleLED(i);
                RefreshKeyboardPreview();
            });
            key_buttons_.push_back(button);
        }
        scroll->setWidget(board);
        layout->addWidget(scroll);
        auto* sdk_hint = new QLabel("For Python: run the SDK server in the same OpenRGB instance and enable All Controllers. "
                                   "Effects should list this keyboard under Direct.", widget_);
        sdk_hint->setWordWrap(true);
        layout->addWidget(sdk_hint);
        auto* input_warning = new QLabel("Hardware warning: very frequent Custom / Per-Key color updates can make some key presses stick or go missing. "
                                        "Stop the effect if input behaves incorrectly. The plugin does not cap your effect FPS.", widget_);
        input_warning->setWordWrap(true);
        input_warning->setStyleSheet("color: #e6ad55;");
        layout->addWidget(input_warning);
        preview_timer_ = new QTimer(widget_);
        connect(preview_timer_, &QTimer::timeout, widget_, [this]() { RefreshKeyboardPreview(); });
        preview_timer_->start(250);
        RefreshKeyboardPreview();
        layout->addStretch();
    }
    return widget_;
}

void AulaHEPlugin::RefreshKeyboardPreview()
{
    if(!device_) return;
    const bool connected = device_->IsConnected();
    if(status_)
    {
        const QString state = connected ? "WIN68 connected" : "Waiting for WIN68 USB connection";
        const QString text = QString("%1 | HID reports: %2 | write errors: %3")
                                 .arg(state).arg(device_->ReportsSent()).arg(device_->WriteErrors());
        if(status_->text() != text) status_->setText(text);
    }
    if(!controller_ || !widget_->isVisible()) return;
    for(unsigned int i = 0; i < key_buttons_.size(); ++i)
    {
        const RGBColor color = controller_->GetZoneColor(0, i);
        const int r = RGBGetRValue(color), g = RGBGetGValue(color), b = RGBGetBValue(color);
        const bool light = (r * 299 + g * 587 + b * 114) > 140000;
        const QString style = QString("background-color: rgb(%1,%2,%3); color: %4;")
                                  .arg(r).arg(g).arg(b).arg(light ? "black" : "white");
        if(key_buttons_[i]->styleSheet() != style) key_buttons_[i]->setStyleSheet(style);
    }
}

QMenu* AulaHEPlugin::GetTrayMenu() { return nullptr; }

void AulaHEPlugin::Unload()
{
    reconnect_timer_.stop();
    if(watching_hotplug_)
    {
        hid_hotplug_deregister_callback(hotplug_handle_);
        watching_hotplug_ = false;
    }
    hotplug_dispatch_.reset();
    if(preview_timer_) preview_timer_->stop();
    if(registration_.valid())
    {
        // Let the UI service Effects' blocking device-list callback while we
        // wait; the API and controller must outlive the registration thread.
        while(registration_.wait_for(std::chrono::milliseconds(0)) != std::future_status::ready)
            QCoreApplication::processEvents(QEventLoop::AllEvents, 20);
        registration_.get();
    }
    if(api_ && controller_)
    {
        api_->UnregisterVirtualRGBController(controller_);
        api_->DeleteVirtualRGBController(controller_);
        controller_ = nullptr;
        if(device_) device_->AttachController(nullptr);
    }
    if(device_)
    {
        device_->Disconnect();
        device_.reset();
    }
    api_ = nullptr;
}

void AulaHEPlugin::OnProfileAboutToLoad() {}
void AulaHEPlugin::OnProfileLoad(nlohmann::json) {}
nlohmann::json AulaHEPlugin::OnProfileSave() { return nlohmann::json::object(); }
unsigned char* AulaHEPlugin::OnSDKCommand(unsigned int, unsigned char*, unsigned int*) { return nullptr; }
void AulaHEPlugin::ProfileManagerUpdated(unsigned int) {}
void AulaHEPlugin::ResourceManagerUpdated(unsigned int) {}
void AulaHEPlugin::SettingsManagerUpdated(unsigned int) {}
