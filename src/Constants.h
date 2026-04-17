//
// Created by eeytan on 2026-03-31.
//
#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <QHash>
#include <QString>
#include <quuid.h>

constexpr int MAX_COUNT = 20;
constexpr int MINUTES = 1440;
constexpr double MG_TO_MMOL_RATIO = 0.555;
constexpr int FETCH_INTERVAL_MS = 5 * 60 * 1000; // 5 minutes

enum LOCATION {
    US = 0,         // United States
    OUTSIDE_US = 1, // Outside United States
    JP = 2,         // Japan
};

inline const auto APPLICATION_ID = QUuid("d8665ade-9673-4e27-9ff6-92db4ce13d13");

// Dexcom base API urls
inline const QHash<LOCATION, QString> DexcomServers = {
    { US,
        "https://share2.dexcom.com/ShareWebServices/Services" },    // United States
    { OUTSIDE_US,
        "https://shareous1.dexcom.com/ShareWebServices/Services"
}, // Outside United States
    { JP,
        "https://share.dexcom.jp/ShareWebServices/Services" },      // Japan
};

// Trend directions mapping
inline const QHash<QString, QString> DexcomTrendDirections = {
    { "None", "" }, // unconfirmed
    { "DoubleUp", "↑↑" },
    { "SingleUp", "↑" },
    { "FortyFiveUp", "↗" },
    { "Flat", "→" },
    { "FortyFiveDown", "↘" },
    { "SingleDown", "↓" },
    { "DoubleDown", "↓↓" },
    { "NotComputable", "?" }, // unconfirmed
    { "RateOutOfRange", "-" }, // unconfirmed
};

enum UNITS {
    MG_DL = 0,
    MMOL_L = 1
};

enum class JSON_KEYS {
    VALUE,
    TREND,
    DATE_TIME,
};

inline const QHash<JSON_KEYS, QString> JsonKeys = {
    { JSON_KEYS::VALUE, "Value" },
    { JSON_KEYS::TREND, "Trend" },
    { JSON_KEYS::DATE_TIME, "DT" },
};

enum DEXCOM_PATHS {
    ACCOUNT_ID_FROM_NAME_PATH,
    SESSION_FROM_ACCOUNT_ID_PATH,
    GET_GLUCOSE_READING_PATH,
    SESSION_ID_PARAMETER_NAME,
    DEFAULT_MINUTES,
    MINUTES_PARAMETER_NAME,
    DEFAULT_MAXIMUM_COUNT,
    MAXIMUM_COUNT_PARAMETER_NAME,
};


inline const QHash<DEXCOM_PATHS, QString> DexcomPaths = {
    { ACCOUNT_ID_FROM_NAME_PATH, "/General/AuthenticatePublisherAccount" },
    { SESSION_FROM_ACCOUNT_ID_PATH, "/General/LoginPublisherAccountById" },
    { GET_GLUCOSE_READING_PATH, "/Publisher/ReadPublisherLatestGlucoseValues" },
    { SESSION_ID_PARAMETER_NAME, "sessionId" },
    { DEFAULT_MINUTES, "3600" },
    { MINUTES_PARAMETER_NAME, "minutes" },
    { DEFAULT_MAXIMUM_COUNT, "1" },
    { MAXIMUM_COUNT_PARAMETER_NAME, "maxcount" },
};

#endif // CONSTANTS_H
