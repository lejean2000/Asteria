#ifndef MISTRALAPI_H
#define MISTRALAPI_H

#include <QObject>
#include <QJsonObject>
#include <QJsonArray>
#include <QJsonDocument>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QSettings>

class MistralAPI : public QObject
{
    Q_OBJECT
public:
    explicit MistralAPI(QObject *parent = nullptr);
    ~MistralAPI();



    // Chart interpretation
    void interpretChart(const QJsonObject &chartData);

    // Get the last error message
    QString getLastError() const;
    QString getApiKey() const { return m_apiKey; }
    QString modelName() const { return m_model; }


signals:
    void interpretationReady(const QString &interpretation);
    void error(const QString &errorMessage);
    void transitInterpretationReady(const QString &interpretation);


private slots:
    void handleNetworkReply(QNetworkReply *reply);

private:
    // Helper methods
    QJsonObject createPrompt(const QJsonObject &chartData);
    QString formatInterpretation(const QJsonObject &response);
    QJsonArray buildGroupedTransitJson(const QString &rawTransitData) const;

    // Settings management
    QString getSettingsPath() const;

    // Network management
    QNetworkAccessManager *m_networkManager;

    // API configuration
    QString m_apiKey;
    QString m_apiEndpoint;
    QString m_model;
    int m_maxTokens;
    double m_temperature;
    // State
    QString m_lastError;
    bool m_requestInProgress;
    QString m_language;

public:
    QJsonObject createTransitPrompt(const QJsonObject &transitData);
    // The exact {"transits": [...], "natal": {...}} payload sent to the AI
    QJsonObject buildTransitPayload(const QJsonObject &transitData) const;

public slots:
    void interpretTransits(const QJsonObject &transitData);
    void setLanguage(const QString& language) {
        m_language = language.trimmed().isEmpty() ? "English" : language.trimmed();
    }
    bool loadActiveModel();

};

#endif // MISTRALAPI_H
