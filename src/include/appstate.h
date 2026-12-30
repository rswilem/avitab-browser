#ifndef APPSTATE_H
#define APPSTATE_H

#include <string>
#include <vector>
#include <XPLMDisplay.h>
#include "button.h"
#include "browser.h"
#include "statusbar.h"
#include "notification.h"

struct AvitabDimensions {
    short x;
    short y;
    unsigned short width;
    unsigned short height;
    unsigned short textureWidth;
    unsigned short textureHeight;
    unsigned short browserWidth;
    unsigned short browserHeight;
    static constexpr unsigned char bytesPerPixel = 4;
};

struct AppConfiguration {
    std::string homepage;
    bool audio_muted;
    unsigned short minimum_width;
    unsigned char scroll_speed;
    std::string forced_language;
    std::string user_agent;
    bool hide_addressbar;
    unsigned char framerate;
    struct StatusBarIcon {
        std::string icon;
        std::string url;
    };
    std::vector<StatusBarIcon> statusbarIcons;
#if DEBUG
    float debug_value_1; // browser offsetStart
    float debug_value_2; // browser offsetEnd
    float debug_value_3; // Y of spinner + back button + status bar icons + active tab name
    float debug_value_4; // main menu ("Browser") button X
    float debug_value_5; // main menu ("Browser") button Y
#endif
};

enum AircraftVariant: unsigned char {
    VariantUnknown = 0,
    VariantZibo738,
    VariantFelis742,
    VariantLevelUp737,
    VariantJustFlight,
    VariantIXEG737,
    VariantAirfoillabsC172,
    VariantFelis742Cargo,
};

typedef std::function<void()> CallbackFunc;

struct DelayedTask {
    CallbackFunc func;
    float executeAfterElapsedSeconds;
};

class AppState {
private:
    AppState();
    ~AppState();
    static AppState* instance;
    bool shouldBrowserVisible;
    std::vector<DelayedTask> tasks;
    std::vector<Button *> buttons;
    Notification *notification;
    // Notifications awaiting teardown. A notification's dismiss button deletes
    // it from inside its own click callback, so the actual destroy+delete is
    // deferred to the next update() where no button list is being iterated.
    std::vector<Notification *> notificationsPendingDeletion;
    Button *mainMenuButton;
    bool loadAvitabConfig();
    bool fileExists(std::string filename);
    void determineAircraftVariant();

public:
    XPLMWindowID mainWindow;
    float brightness;
    AvitabDimensions tabletDimensions;
    AppConfiguration config;
    AircraftVariant aircraftVariant = VariantUnknown;
    bool pluginInitialized = false;
    bool shouldCaptureClickEvents = false;
    // AviTab.json "aircraft_managed" (AviTab 1.1.0+): the aircraft passes tablet clicks to AviTab.
    bool aircraftManaged = false;
    bool hasPower = false;
    bool browserVisible = false;
    Statusbar *statusbar;
    Browser *browser;
    CursorType activeCursor;
    
    static AppState* getInstance();
    bool initialize();
    void deinitialize();

    void update();
    void draw();
    
    bool updateButtons(float normalizedX, float normalizedY, ButtonState state);
    void registerButton(Button *button);
    void unregisterButton(Button *button);
    
    void showBrowser(std::string url = "");
    void hideBrowser();
    void showNotification(Notification *notification);
    void executeDelayed(CallbackFunc func, float delaySeconds);
    bool loadConfig(bool isReloading = true);
    bool saveConfigValue(const std::string &section, const std::string &key, const std::string &value);
};

#endif
