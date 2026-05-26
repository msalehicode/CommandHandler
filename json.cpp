// #include "json.h"

// Json::Json(QObject *parent)
//     : QObject{parent}
// {}

// QJsonObject Json::parseJsonObject(const QString &jsonString, QString &errorString) {
//     QJsonParseError parseError;
//     QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8(), &parseError);

//     if (parseError.error != QJsonParseError::NoError) {
//         errorString = QString("JSON parsing error: %1 at line %2, column %3")
//         .arg(parseError.errorString())
//             .arg(parseError.line)
//             .arg(parseError.column);
//         qWarning() << errorString;
//         return QJsonObject();
//     }

//     if (!doc.isObject()) {
//         errorString = "JSON is not an object.";
//         qWarning() << errorString;
//         return QJsonObject();
//     }
//     return doc.object();
// }

// QJsonArray Json::parseJsonArray(const QString &jsonString, QString &errorString) {
//     QJsonParseError parseError;
//     QJsonDocument doc = QJsonDocument::fromJson(jsonString.toUtf8(), &parseError);

//     if (parseError.error != QJsonParseError::NoError) {
//         errorString = QString("JSON parsing error: %1 at line %2, column %3")
//         .arg(parseError.errorString())
//             .arg(parseError.line)
//             .arg(parseError.column);
//         qWarning() << errorString;
//         return QJsonArray();
//     }

//     if (!doc.isArray()) {
//         errorString = "JSON is not an array.";
//         qWarning() << errorString;
//         return QJsonArray();
//     }
//     return doc.array();
// }

// QString Json::generateJsonString(const QJsonObject &jsonObject, bool prettyPrint) {
//     QJsonDocument doc(jsonObject);
//     QString jsonString = prettyPrint ? doc.toJson(QJsonDocument::Indented)
//                                      : doc.toJson(QJsonDocument::Compact);
//     if (doc.isNull() && !jsonObject.isEmpty()) {
//         qWarning() << "Failed to generate JSON string from object.";
//         return QString();
//     }
//     return jsonString;
// }

// QString Json::generateJsonString(const QJsonArray &jsonArray, bool prettyPrint) {
//     QJsonDocument doc(jsonArray);
//     QString jsonString = prettyPrint ? doc.toJson(QJsonDocument::Indented)
//                                      : doc.toJson(QJsonDocument::Compact);
//     if (doc.isNull() && !jsonArray.isEmpty()) {
//         qWarning() << "Failed to generate JSON string from array.";
//         return QString();
//     }
//     return jsonString;
// }

// QString Json::getString(const QJsonObject &obj, const QString &key, const QString &defaultValue) {
//     if (obj.contains(key) && obj[key].isString()) {
//         return obj[key].toString();
//     }
//     return defaultValue;
// }

// int Json::getInt(const QJsonObject &obj, const QString &key, int defaultValue) {
//     if (obj.contains(key) && obj[key].isDouble()) {
//         return static_cast<int>(obj[key].toInt());
//     }
//     return defaultValue;
// }

// double Json::getDouble(const QJsonObject &obj, const QString &key, double defaultValue) {
//     if (obj.contains(key) && obj[key].isDouble()) {
//         return obj[key].toDouble();
//     }
//     return defaultValue;
// }

// bool Json::getBool(const QJsonObject &obj, const QString &key, bool defaultValue) {
//     if (obj.contains(key) && obj[key].isBool()) {
//         return obj[key].toBool();
//     }
//     return defaultValue;
// }
