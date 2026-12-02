#ifndef CHARTCALCULATOR_H
#define CHARTCALCULATOR_H

#include <QObject>
#include <QDate>
#include <QTime>
#include <QString>
#include <QVector>
#include "astro_types.h"
#include "daemoncalculator.h"

// Forward declare Swiss Ephemeris types to avoid including C headers in header
typedef void* SWEPH_HANDLE;

// Structure to hold planet information
struct PlanetData {
    Planet  id;        // strongly-typed celestial body identifier
    QString sign;
    double longitude;
    double latitude;
    QString house;
    bool isRetrograde=false;
};

// Structure to hold house information
struct HouseData {
    QString id;
    QString sign;
    double longitude;
};

// Structure to hold angle information
struct AngleData {
    QString id;
    QString sign;
    double longitude;
};

// Structure to hold aspect information
struct AspectData {
    Planet     planet1;
    Planet     planet2;
    AspectType aspectType;
    double     orb;
};

// Structure to hold the complete chart data
struct ChartData {
    QVector<PlanetData> planets;
    QVector<HouseData> houses;
    QVector<AngleData> angles;
    QVector<AspectData> aspects;
    QDate returnDate;
    QTime returnTime;
    double returnJulianDay = 0.0;
};

// Structure for eclipse data
struct EclipseData {
    QDate date;
    QTime time;
    double julianDay;
    QString type;
    double magnitude;
    double latitude;   // Geographic latitude where the eclipse is maximum
    double longitude;  // Geographic longitude where the eclipse is maximum
};

class ChartCalculator : public QObject
{
    Q_OBJECT
public:
    explicit ChartCalculator(QObject *parent = nullptr);
    ~ChartCalculator();

    // Initialize Swiss Ephemeris
    bool initialize();


    // Calculate chart with the given birth data
    ChartData calculateChart(const QDate &birthDate,
                             const QTime &birthTime,
                             const QString &utcOffset,
                             const QString &latitude,
                             const QString &longitude,
                             const QString &houseSystem,
                             double orbMax = 8.0);

    // Calculate transits
    QString calculateTransits(const QDate &birthDate,
                              const QTime &birthTime,
                              const QString &utcOffset,
                              const QString &latitude,
                              const QString &longitude,
                              const QDate &transitStartDate,
                              int numberOfDays,
                              bool draconic = false);

    // New methods using Swiss Ephemeris

    // Calculate solar return for a specific year
    ChartData calculateSolarReturn(const QDate &birthDate,
                                   const QTime &birthTime,
                                   const QString &utcOffset,
                                   const QString &latitude,
                                   const QString &longitude,
                                   const QString &houseSystem,

                                   int year);

    // Calculate Saturn return
    ChartData calculateSaturnReturn(const QDate &birthDate,
                                    const QTime &birthTime,
                                    const QString &utcOffset,
                                    const QString &latitude,
                                    const QString &longitude,
                                    const QString &houseSystem,
                                    int returnNumber = 1);

    // Find eclipses in a date range

    QVector<EclipseData> findEclipses(const QDate &startDate,
                                      const QDate &endDate,
                                      bool solarEclipses = true,
                                      bool lunarEclipses = true);

    ChartData calculateLunarReturn(
    const QDate &birthDate,
    const QTime &birthTime,
    const QString &utcOffset,
    const QString &latitude,
    const QString &longitude,
    const QString &houseSystem,
    const QDate &targetDate // The date for which to find the lunar return
    );

    ChartData calculateJupiterReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);

    ChartData calculateVenusReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);

    ChartData calculateMarsReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);

    ChartData calculateMercuryReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);

    ChartData calculateUranusReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);

    ChartData calculateNeptuneReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);

    ChartData calculatePlutoReturn(
        const QDate &birthDate,
        const QTime &birthTime,
        const QString &utcOffset,
        const QString &latitude,
        const QString &longitude,
        const QString &houseSystem,
        int returnNumber);


    // Check if the calculator is available
    bool isAvailable() const;

    // Get the last error message
    QString getLastError() const;

private:
    //ChartData parseOutput(const QString &output);

    // Helper methods for Swiss Ephemeris calculations
    double dateTimeToJulianDay(const QDateTime &dateTime, const QString &utcOffset) const;
    QDateTime julianDayToDateTime(double jd, const QString &utcOffset = "+0:00") const;


    QString getZodiacSign(double longitude) const;
    QString findHouse(double longitude, const QVector<HouseData> &houses) const;
    QVector<AspectData> calculateAspects(const QVector<PlanetData> &planets, double orbMax) const;

public:
    // Calculate aspects between two different planet sets (for bi-wheel interaspects)
    QVector<AspectData> calculateInteraspects(const QVector<PlanetData> &outerPlanets,
                                              const QVector<PlanetData> &innerPlanets,
                                              double orbMax = 8.0) const;

    // Derive the draconic chart from an already-calculated natal chart: a rigid
    // rotation of every longitude so the natal North Node sits at 0° Aries.
    // House placement and aspects are unaffected by a rigid rotation, so only
    // longitude/sign are recomputed.
    ChartData calculateDraconicChart(const ChartData &natal) const;

    // Ephemeris inputs for the presiding daemon / genius methods (Agrippa).
    // Independent of the user's house system: these always use Alcabitius.
    DaemonInputs calculateDaemonInputs(const QDate &birthDate,
                                       const QTime &birthTime,
                                       const QString &utcOffset,
                                       const QString &latitude,
                                       const QString &longitude,
                                       QString *error = nullptr) const;

    // Swiss Ephemeris calculation methods
    QVector<HouseData> calculateHouseCusps(double jd, double lat, double lon, const QString &houseSystem) const;
    QVector<PlanetData> calculatePlanetPositions(double jd, const QVector<HouseData> &houses) const;

    void addSyzygyAndParsFortuna(QVector<PlanetData> &planets, double jd, const QVector<HouseData> &houses, const QVector<AngleData> &angles) const;

    QVector<AngleData> calculateAngles(double jd, double lat, double lon, const QString &houseSystem) const;


    // Find specific planetary event (for returns)
    double findPlanetaryEvent(int planet, double startJd, double targetLongitude) const;

    QString m_lastError;
    QString m_ephemerisPath;private:

    bool m_isInitialized;
    QString houseSystem = "Placidus";
    //QString houseSystem;
    void calculateAdditionalBodies(QVector<PlanetData> &planets, double jd,const QVector<HouseData> &houses) const;


    bool calculateSunriseSunset(
        const QDate &date,
        double latitude,
        double longitude,
        QDateTime &sunrise,
        QDateTime &sunset,
        QString &errorMsg
        );

};

#endif // CHARTCALCULATOR_H

