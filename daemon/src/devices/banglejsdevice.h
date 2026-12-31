#ifndef BANGLEJSDEVICE_H
#define BANGLEJSDEVICE_H

#include "abstractdevice.h"
#include "activitykind.h"
#include "activitysample.h"
#include "activitysummary.h"
#include "bangleacttrkrecord.h"
#include "bangleappinfo.h"
#include "bangleappinstaller.h"
#include "banglefirmwareinfo.h"
#include <QObject>
#include <QTimer>
#include <map>
#include <optional>

class BangleJSDevice : public AbstractDevice
{
public:
    static inline std::map<QString, QString> NavigationIconToActionMap = {
        // {"Pure Maps icon", "bangle navigation action"}; an icon not listed here gives "continue"
        // Sources:
        // - Pure Maps icon names: file names without -black/-white in
        //   https://github.com/rinigus/pure-maps/tree/master/qml/icons/navigation
        // - Bangle actions: the arrows showMapMessage() draws in
        //   https://github.com/espruino/BangleApps/blob/master/apps/messagegui/app.js
        //   (Gadgetbridge sends the same names: onSetNavigationInfo() in BangleJSDeviceSupport.java,
        //   https://codeberg.org/Freeyourgadget/Gadgetbridge, service/devices/banglejs)
        { "arrive", "finish" },
        { "arrive-left", "finish" },
        { "arrive-right", "finish" },
        { "arrive-straight", "finish" },
        { "away-from-route", "offroute" },
        { "close", "continue" },
        { "continue", "continue" },
        { "continue-left", "left" },
        { "continue-right", "right" },
        { "continue-slight-left", "left_slight" },
        { "continue-slight-right", "right_slight" },
        { "continue-straight", "continue" },
        { "continue-uturn", "uturn_left" },
        { "depart", "continue" },
        { "depart-left", "left" },
        { "depart-right", "right" },
        { "depart-straight", "continue" },
        { "end-of-road-left", "left" },
        { "end-of-road-right", "right" },
        { "ferry", "continue" },
        { "flag", "continue" },
        { "fork", "continue" },
        { "fork-left", "keep_left" },
        { "fork-right", "keep_right" },
        { "fork-slight-left", "keep_left" },
        { "fork-slight-right", "keep_right" },
        { "fork-straight", "continue" },
        { "invalid", "continue" },
        { "invalid-left", "left" },
        { "invalid-right", "right" },
        { "invalid-slight-left", "left_slight" },
        { "invalid-slight-right", "right_slight" },
        { "invalid-straight", "continue" },
        { "invalid-uturn", "uturn_left" },
        { "merge-left", "keep_left" },
        { "merge-right", "keep_right" },
        { "merge-slight-left", "keep_left" },
        { "merge-slight-right", "keep_right" },
        { "merge-straight", "continue" },
        { "navigation-start", "continue" },
        { "new-name-left", "left" },
        { "new-name-right", "right" },
        { "new-name-sharp-left", "left_sharp" },
        { "new-name-sharp-right", "right_sharp" },
        { "new-name-slight-left", "left_slight" },
        { "new-name-slight-right", "right_slight" },
        { "new-name-straight", "continue" },
        { "notification-left", "left" },
        { "notification-right", "right" },
        { "notification-sharp-left", "left_sharp" },
        { "notification-sharp-right", "right_sharp" },
        { "notification-slight-left", "left_slight" },
        { "notification-slight-right", "right_slight" },
        { "notification-straight", "continue" },
        { "off-ramp-left", "keep_left" },
        { "off-ramp-right", "keep_right" },
        { "off-ramp-slight-left", "keep_left" },
        { "off-ramp-slight-right", "keep_right" },
        { "on-ramp-left", "keep_left" },
        { "on-ramp-right", "keep_right" },
        { "on-ramp-sharp-left", "keep_left" },
        { "on-ramp-sharp-right", "keep_right" },
        { "on-ramp-slight-left", "keep_left" },
        { "on-ramp-slight-right", "keep_right" },
        { "on-ramp-straight", "continue" },
        { "position-unknown-low-signal", "offroute" },
        { "position-unknown-no-signal", "offroute" },
        { "rotary", "roundabout_straight" },
        { "rotary-left", "roundabout_left" },
        { "rotary-right", "roundabout_right" },
        { "rotary-sharp-left", "roundabout_left" },
        { "rotary-sharp-right", "roundabout_right" },
        { "rotary-slight-left", "roundabout_left" },
        { "rotary-slight-right", "roundabout_right" },
        { "rotary-straight", "roundabout_straight" },
        { "roundabout", "roundabout_straight" },
        { "roundabout-left", "roundabout_left" },
        { "roundabout-right", "roundabout_right" },
        { "roundabout-sharp-left", "roundabout_left" },
        { "roundabout-sharp-right", "roundabout_right" },
        { "roundabout-slight-left", "roundabout_left" },
        { "roundabout-slight-right", "roundabout_right" },
        { "roundabout-straight", "roundabout_straight" },
        { "turn-left", "left" },
        { "turn-right", "right" },
        { "turn-sharp-left", "left_sharp" },
        { "turn-sharp-right", "right_sharp" },
        { "turn-slight-left", "left_slight" },
        { "turn-slight-right", "right_slight" },
        { "turn-straight", "continue" },
        { "updown", "continue" },
        { "uturn", "uturn_left" },
        { "wrong-direction", "offroute" },
    };

    static inline std::map<QString, QString> AppToIconMap = {
        // {"ubuntu/SFOS name", "bangle name"}
        // Sources:
        // - https://github.com/espruino/BangleApps/blob/master/apps/messageicons/icons/icon_names.json
        // - https://open-store.io  (Ubuntu Touch app IDs)
        // - https://sailfishos-chum.github.io  (SailfishOS Chum packages)

        {"Lomiri Telephony Service Indicator", "sms message"}, // UT: SMS
        {"dekko2.dekkoproject_dekko", "mail"},  // UT: Email client
        {"teleports.ubports", "telegram"},      // UT: TELEports
        {"teleports.ubports_teleports", "telegram"}, // UT: TELEports
        {"depecher", "telegram"},               // SFOS
        {"fernschreiber", "telegram"},          // SFOS
        {"sailorgram", "telegram"},             // SFOS (old/unmaintained)
        {"telegram", "telegram"},               // generic / Android layer
        {"yottogram", "telegram"},              // SFOS
        {"piepmatz", "twitter"},                // SFOS
        {"tweetian", "twitter"},                // SFOS
        {"twitter", "twitter"},                 // generic
        {"whatsapp", "whatsapp"},
        {"textsecure.nanuc", "signal"},         // UT: Axolotl (Signal client)
        {"cinny.danfro_cinny", "element"},      // UT: Cinny UT
        {"fluffychat.christianpauly", "element"}, // UT: FluffyChat
        {"fluffychatflutter.red", "element"},   // UT: FluffyChat (Flutter)
        {"harbour-sailtrix", "element"},        // SFOS: Sailtrix
        {"harbour-hydrogen", "element"},        // SFOS: Hydrogen
        {"harbour-matrix", "element"},          // SFOS: harbour-matrix
        {"harbour-determinant", "element"},     // SFOS: Determinant
        {"harbour-tooter", "mastodon"},         // SFOS
        {"harbour-tooterb", "mastodon"},        // SFOS (beta branch)
        {"im.kaidan.kaidan", "chat"},           // UT: Kaidan
        {"harbour-kaidan", "chat"},             // SFOS: Kaidan (via Chum)
        {"harbour-shmoose", "chat"},            // SFOS: Shmoose
        {"harbour-pingyou", "chat"},            // SFOS: PingYou
        {"harbour-sailslack", "slack"},         // SFOS (notifications unreliable)
        {"rocketchat.pparent", "chat"},         // UT (no Bangle icon → "chat")
        {"deltatouch.lotharketterer", "chat"},  // UT: DeltaTouch
        {"facebook", "facebook"},
        {"messenger", "messenger"},
        {"instagram", "instagram"},
        {"snapchat", "snapchat"},
        {"skype", "skype"},
    };

    explicit BangleJSDevice(const QString &pairedName, QObject *parent = 0);

    Amazfish::Features supportedFeatures() const override;
    Amazfish::DataTypes supportedDataTypes() const override;
    QString deviceType() const override;
    void abortOperations() override;

    void sendAlert(const Amazfish::WatchNotification &notification) override;
    void sendAlertClosed(quint32 nid, quint32 reason) override;

    void incomingCall(const QString &caller) override;
    void incomingCallEnded() override;

    void refreshInformation() override;
    void requestScreenshot() override;
    void immediateAlert(int level) override;
    QString information(Amazfish::Info i) const override;

    Q_SLOT void authenticated(bool ready);

    void prepareFirmwareDownload(const AbstractFirmwareInfo *info) override;
    void startDownload() override;
    AbstractFirmwareInfo *firmwareInfo(const QByteArray &bytes, const QString &path) override;
    QVariantMap settingsPages() const override;

    //Music
    void setMusicStatus(bool playing, const QString &title, const QString &artist, const QString &album, int duration = 0, int position = 0) override;

    //Navigation
    void navigationRunning(bool running) override;
    void navigationNarrative(const QString& flag, const QString& narrative, const QString& manDist,
        int progress, const QString& street) override;

    void fetchData(Amazfish::DataTypes dataTypes) override;

    bool operationRunning() override;

    //Weather
    void sendWeather(CurrentWeather *weather) override;

    void applyDeviceSetting(Amazfish::Settings s) override;
    void syncCalendar(QList<watchfish::CalendarEvent> &eventlist) override;

protected:
    virtual void onPropertiesChanged(QString interface, QVariantMap map, QStringList list);
    QBLEService* drv_createService(const QString &uuid, const QString &path) override;

private:
    void initialise();
    Q_SLOT void serviceEvent(uint8_t event);
    Q_SLOT void handleRxJson(const QJsonObject &json);
    Q_SLOT void screenshotReceived(const QByteArray& bmp);

    void downloadActivityData();
    void downloadSportsData();

    bool m_operationRunning = false;
    Amazfish::DataTypes m_pendingDataTypes; // fetched when the running operation ends
    bool m_initialised = false;
    void setOperationRunning(bool running);
    int m_infoBatteryLevel = 0;
    int m_steps = 0;
    QDate m_stepsDay; // the day m_steps counts
    double m_heartrate = 0;
    QString m_firmwareVersion;
    QString m_hardwareVersion;
    int m_lastReplyId = 0;
    QString m_lastReplyText;

    QList<ActivitySample> m_samples;
    bool saveActivitySamples();
    ActivityKind::Type convertToActivityKind(const QString &bangle_kind);

    ActivitySummary m_summary;
    QString m_synced_activity_id;
    void fetchActivityRec(const QString &recId);
    QList<BangleActTrkRecord> m_activityRecords;
    bool saveSportData();
    QString activityRecordsToGpx();
    QString activityRecordsToTcx();
    void fillWorkoutMetrics();

    QTimer m_navigationTimer; // merges the calls for one maneuver
    QString m_navigationAction;
    QString m_navigationText;
    QString m_navigationDistance;
    void sendNavigation();

    QNetworkAccessManager *m_manager;
    void networkReply();

    // App store: the app chosen on the install page (owned by DeviceInterface) and the apps on the watch
    const BangleAppInfo* m_appInfo = nullptr;
    const BangleFirmwareInfo* m_firmwareInfo = nullptr; // a firmware chosen on the install page, the same way
    bool m_firmwareRunning = false; // the watch restarts at the end, no app list
    BangleAppInstaller* m_appInstaller = nullptr;
    QString m_installedApps;
    bool m_loadAfterAppList = false; // restart the watch after an install, once the app list is read
    void requestInstalledApps();

    void setTime();
    void setUserGoal(uint steps);
    void setUserProfile();
    void setUserGoalAlert(bool enabled);
    void setAlarms();

    QString alertIcon(const QString &appname) const;

    void forceCalendarSync(); // request list of events in bangle.js
    void syncCalendarWithDeviceIds(QList<int> &deviceIds);
    void sendCalendarEvent(int id, const watchfish::CalendarEvent &event); // send single event (create or replace)
    void removeEventReminder(int id); // remove single event from device
    QMap<QString, int> m_event_id_map; // maps calendar event uid to device id
    QMap<QString, QString> m_event_sent; // maps calendar event uid to the fields last sent
    std::optional<QList<watchfish::CalendarEvent>> m_eventlist; // list of all events which should go to device
    int m_next_event_id = 1;

    void actTrksList(const QList<QString> &available);
    QDateTime parseActTrkDateTime(const QString &str);


};

#endif // BANGLEJSDEVICE_H
