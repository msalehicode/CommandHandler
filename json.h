// #ifndef JSON_H
// #define JSON_H

// #include <QObject>

// #include <QJsonDocument>
// #include <QJsonObject>
// #include <QJsonArray>
// #include <QString>
// #include <QVariant>
// #include <QDebug>



// class Json : public QObject
// {
//     Q_OBJECT
// public:
//     // --- Static JSON Parsing Functions ---

//     explicit Json(QObject *parent = nullptr);

//     /**
//      * @brief Parses a JSON string and returns a QJsonObject.
//      * @param jsonString The JSON string to parse.
//      * @param errorString Output parameter for any parsing errors.
//      * @return QJsonObject containing the parsed data. Returns an empty QJsonObject if parsing fails.
//      */
//     static QJsonObject parseJsonObject(const QString& jsonString, QString& errorString);

//     /**
//      * @brief Parses a JSON string and returns a QJsonArray.
//      * @param jsonString The JSON string to parse.
//      * @param errorString Output parameter for any parsing errors.
//      * @return QJsonArray containing the parsed data. Returns an empty QJsonArray if parsing fails.
//      */
//     static QJsonArray parseJsonArray(const QString& jsonString, QString& errorString);

//     // --- Static JSON Generator Functions ---

//     /**
//      * @brief Generates a JSON string from a QJsonObject.
//      * @param jsonObject The QJsonObject to serialize.
//      * @param prettyPrint If true, formats the JSON for readability.
//      * @return JSON string. Returns an empty string if serialization fails.
//      */
//     static QString generateJsonString(const QJsonObject& jsonObject, bool prettyPrint = false);

//     /**
//      * @brief Generates a JSON string from a QJsonArray.
//      * @param jsonArray The QJsonArray to serialize.
//      * @param prettyPrint If true, formats the JSON for readability.
//      * @return JSON string. Returns an empty string if serialization fails.
//      */
//     static QString generateJsonString(const QJsonArray& jsonArray, bool prettyPrint = false);

//     // --- Static Helper functions for easier data access ---

//     static QString getString(const QJsonObject& obj, const QString& key, const QString& defaultValue = "");

//     static int getInt(const QJsonObject& obj, const QString& key, int defaultValue = 0);

//     static double getDouble(const QJsonObject& obj, const QString& key, double defaultValue = 0.0);

//     static bool getBool(const QJsonObject& obj, const QString& key, bool defaultValue = false);
// };

// #endif // JSON_H
