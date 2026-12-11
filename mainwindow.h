#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QCloseEvent>
#include <QComboBox>
#include <QDateTime>
#include <QElapsedTimer>
#include <QHash>
#include <QLabel>
#include <QLineEdit>
#include <QList>
#include <QMainWindow>
#include <QMenu>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QPushButton>
#include <QString>
#include <QStringList>
#include <QStyle>
#include <QSystemTrayIcon>
#include <QTableWidget>
#include <QTimer>
#include <QVector>

class QSettings;

struct IpHistoryEntry {
    QDateTime timestamp;
    QString ipv4;
    QString ipv6;
};

// Snapshot of one row in the interfaces table, used to skip needless rebuilds.
struct InterfaceEntry {
    QString name;
    QString addresses;
    QString mac;
    bool active = false;
    QString type;

    bool operator==(const InterfaceEntry &other) const
    {
        return name == other.name && addresses == other.addresses && mac == other.mac
               && active == other.active && type == other.type;
    }
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

public slots:
    void showWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void onFetchPublicIpFinished(QNetworkReply *reply);
    void onFetchIpv6Finished(QNetworkReply *reply);
    void onFetchGeoInfoFinished(QNetworkReply *reply, const QString &ip);
    void refreshIps();
    void copyToLocalClipboard();
    void copyPublicToClipboard();
    void exportData();
    void toggleAutoRefresh();
    void onThemeToggle();
    void onRefreshIntervalChanged(int index);
    void onTrayActivated(QSystemTrayIcon::ActivationReason reason);
    void showHistory();
    void clearHistory();
    void filterInterfaces();
    void startSpeedTest();
    void runSpeedTestLatencyProbe();
    void onSpeedTestLatencyFinished(QNetworkReply *reply);
    void runSpeedTestDownload();
    void onSpeedTestDownloadFinished(QNetworkReply *reply);
    void runSpeedTestUpload();
    void onSpeedTestUploadFinished(QNetworkReply *reply);
    void finishSpeedTest(const QString &error = QString());

private:
    void setupUi();
    void applyLightTheme();
    void applyDarkTheme();
    void loadSettings();
    void saveSettings();
    void populateInterfaces();
    void fetchPublicIp();
    void finishPublicIpCycle();
    void fetchGeoInfo(const QString &ip);
    void updatePublicIpDisplay();
    void updateLocalIpDisplay();
    void updateStatusIndicator();
    void updateSystemTray();
    void recordHistory();
    void saveHistory();
    void saveGeoCache();
    void toast(const QString &message, int timeoutMs = 3000);

    QNetworkAccessManager *networkManager = nullptr;
    QLabel *localValueLabel = nullptr;
    QLabel *publicValueLabel = nullptr;
    QLabel *geoLocationLabel = nullptr;
    QLabel *statusIndicator = nullptr;
    QLabel *macLabel = nullptr;
    QLabel *hostnameLabel = nullptr;
    QTableWidget *interfacesTable = nullptr;
    QLineEdit *searchBox = nullptr;
    QSystemTrayIcon *trayIcon = nullptr;
    QTimer *autoRefreshTimer = nullptr;
    QNetworkAccessManager *speedTestNetworkManager = nullptr;
    QNetworkReply *speedTestReply = nullptr;
    QElapsedTimer speedTestTimer;
    QVector<double> speedTestLatencies;
    int speedTestLatencyProbes = 0;
    qint64 speedTestDownloadBytes = 0;
    qint64 speedTestDownloadElapsedMs = 0;
    qint64 speedTestUploadElapsedMs = 0;
    QPushButton *themeButton = nullptr;
    QPushButton *autoRefreshButton = nullptr;
    QPushButton *speedTestButton = nullptr;
    QComboBox *intervalCombo = nullptr;

    bool darkTheme;
    bool autoRefreshEnabled;
    bool trayCloseNotified = false;
    qint64 lastTrayToggleTimestamp = 0;

    QString localIpv4;
    QString localIpv6;
    QString publicIpv4;
    QString publicIpv6;
    QString publicIpErrorText = QStringLiteral("Loading...");
    QString publicIpLastError;
    QString publicIpStaleText;
    int publicIpPendingResponses = 0;
    bool publicIpCycleHadSuccess = false;

    QList<IpHistoryEntry> historyList;
    QHash<QString, QString> geoCache;
    // Most-recently-used first; used to evict the oldest entry when full.
    QStringList geoCacheOrder;
    QSettings *settingsStore = nullptr;

    // Last rendered interfaces, so periodic refreshes can skip pointless rebuilds.
    QVector<InterfaceEntry> lastInterfaceEntries;

    int publicIpRequestId = 0;
    int geoRequestId = 0;
    int refreshIntervalMs = 60000;

    static constexpr int kNetworkTimeoutMs = 8000;
    static constexpr int kMaxHistoryEntries = 50;
    static constexpr int kMaxGeoCacheEntries = 100;
};

#endif // MAINWINDOW_H
