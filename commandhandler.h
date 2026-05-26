#ifndef COMMANDHANDLER_H
#define COMMANDHANDLER_H

#include "CommandHandler_global.h"

#include <QObject>
#include <QDebug>
#include <QIODevice>
#include <QDateTime>
#include <QByteArray>
// #include "json.h"


class COMMANDHANDLER_EXPORT CommandHandler : public QObject
{
    Q_OBJECT
public:

    enum class Command
    {
        DefaultCmd, //could not resolve command.

        CurrentMediaMeta,

        ShowControls,

        //modify (has payload)
        ModifyVolume,
        ModifyBrightness,
        ModifyPosition,
        ModifyRotation,
        ModifyPlayRate,
        SpeedHold,

        SNSsecBeforeSpeedup,
        SNSsecAfterSpeedup,
        DontUseThis, //this has a bug i don't know why but when value is 10! on unpacking it couoldnt convert so cmd will be (DefaultCmd)
        SNSspeed,

        Subtitle1WordByWordChunks,
        Subtitle1TextColor,
        Subtitle1BackColor,
        Subtitle1Opacity,
        Subtitle1TextSize,
        Subtitle1PosY,
        Subtitle1Offset,

        Subtitle2WordByWordChunks,
        Subtitle2TextColor,
        Subtitle2BackColor,
        Subtitle2Opacity,
        Subtitle2TextSize,
        Subtitle2PosY,
        Subtitle2Offset,



        //--- for mpris and os buttons those are not toggle
        Play,
        Pause,

        //each click change -/+ 0.5
        SeekBack,
        SeekForth,
        SpeedUp,
        SpeedDown,
        BrightnessUp,
        BrightnessDown,
        VolumeUp,
        VolumeDown,

        //hold-release
        StartSpeeding,
        StopSpeeding,

        //toggle (x=!x)
        PowerToggle,
        SNSToggle,
        MuteToggle,
        ShuffleToggle,
        FullscreenToggle,
        RepeatToggle,
        PreviousToggle,
        NextToggle,
        PlayToggle,
        CustomCursorStatusToggle,
        SteadyAudioDeviceToggle,
        BluetoothHostStatusToggle,
        NetworkHostStatusToggle,
        MprisControlToggle,
        HostPasswordStatusToggle,
        ShowControlsWhenRemoteCommandToggle,
        AutoLoadSubtitlesToggle,

        SubRemoveDomainsToggle,
        SubIgnoreHtmlTagToggle,
        SubCleanSubtitleToggle,
        SubRemoveExtraInfoToggle,


        Subtitle1Status,
        Subtitle1WordByWord,
        Subtitle1TranslateWordByClick,

        Subtitle2Status,
        Subtitle2WordByWord,
        Subtitle2TranslateWordByClick,

        //connection
        Banned,
        Kicked,
        AlreadyConnected,
        ConnectionLost,

        //athentication commands:
        EnterPassword,
        WrongPassword,
        AthenticatedFine,


        //send data..
        ClientInfo, //will send payload (app version, device info, ...)
        VersionIsOutDated,
        VersionNotProvided,

        MediaPlayerData //send whole data/settings/.. on first user connection as payload
    };
    Q_ENUM(Command)


    //to store index ORDER of clientInfo's data
    enum class ClientInfoIndexes
    {
        CI_VERSION_CODE=0, //like 100 which is equal to 1.0.0
        CI_MACHINE_HOST_NAME,
        CI_PLATFORM,
        CI_BUILD_DATE_TIME,
        CI_ARCHITECTURE,
        CI_PRODUCT_NAME,
        CI_KERNEL_TYPE,
        CI_KERNEL_VERSION,
        CI_CPU_ARCHITECTURE,
        CI_BUILD_ABI,
        CI_VERSION_STRING //version like 1.0.1
    };

    //server use QString to readFrom settings, client use Command:: to convert received and do switch over it
    static inline const QMap<QString, CommandHandler::Command> commandKeyMap =
    {
            {"1", Command::CurrentMediaMeta},
            //position , ModifyPosition
            //volume , ModifyVolume
            //isSpeedingUp by Hold/SNS?
            //isPlaying?
            //currentmediaNAme
            // {"App/hostPassword",},
            // {"App/theme",},


            {"SNS/status", Command::SNSToggle},
            {"SNS/secBeforeSpeedup", Command::SNSsecBeforeSpeedup},
            {"SNS/secAfterSpeedup", Command::SNSsecAfterSpeedup},
            {"SNS/speed",  Command::SNSspeed},


            {"App/customCursorStatus", Command::CustomCursorStatusToggle},
            {"App/steadyAudioDevice", Command::SteadyAudioDeviceToggle},
            {"App/bluetoothHostStatus", Command::BluetoothHostStatusToggle},
            {"App/networkHostStatus", Command::NetworkHostStatusToggle},
            {"App/mprisControl", Command::MprisControlToggle},
            // {"App/hostPasswordStatus", Command::HostPasswordStatusToggle},

            {"App/showControlsWhenRemoteCommand", Command::ShowControlsWhenRemoteCommandToggle},           
            {"Media/speedHold", Command::SpeedHold},
            {"Media/rotationAngle", Command::ModifyRotation},
            {"Media/muted", Command::MuteToggle},
            {"Media/autoLoadSubtitles", Command::AutoLoadSubtitlesToggle},
            {"Media/rate",Command::ModifyPlayRate},

            {"Media/sub_removeDomains", Command::SubRemoveDomainsToggle},
            {"Media/sub_ignoreHTMLtags", Command::SubIgnoreHtmlTagToggle},
            {"Media/sub_cleanSubtitle", Command::SubCleanSubtitleToggle},
            {"Media/sub_removeExtraInfo", Command::SubRemoveExtraInfoToggle},

            {"Subtitle1/status", Command::Subtitle1Status},
            {"Subtitle1/wordByWord", Command::Subtitle1WordByWord},
            {"Subtitle1/wordByWordChunks", Command::Subtitle1WordByWordChunks},
            {"Subtitle1/textColor", Command::Subtitle1TextColor},
            {"Subtitle1/backColor", Command::Subtitle1BackColor},
            {"Subtitle1/backOpacity", Command::Subtitle1Opacity},
            {"Subtitle1/textSize", Command::Subtitle1TextSize},
            {"Subtitle1/posY", Command::Subtitle1PosY},
            {"Subtitle1/offset", Command::Subtitle1Offset},

            {"Subtitle2/status", Command::Subtitle2Status},
            {"Subtitle2/wordByWord", Command::Subtitle2WordByWord},
            {"Subtitle2/wordByWordChunks", Command::Subtitle2WordByWordChunks},
            {"Subtitle2/textColor", Command::Subtitle2TextColor},
            {"Subtitle2/backColor", Command::Subtitle2BackColor},
            {"Subtitle2/backOpacity", Command::Subtitle2Opacity},
            {"Subtitle2/textSize", Command::Subtitle2TextSize},
            {"Subtitle2/posY", Command::Subtitle2PosY},
            {"Subtitle2/offset", Command::Subtitle2Offset}
        };


    inline static const QByteArray PING_DATA = "ping";
    inline static const QByteArray PONG_DATA = "pong";


    explicit CommandHandler(QObject *parent = nullptr)
    {
        // m_ds = new QDataStream(&m_dataBuffer, QIODevice::ReadWrite);
        // m_ds->setVersion(QDataStream::Qt_6_9);
    }

    // void test()
    // {
    //     QString val="1";


    //     QString val2;
    //     qint64
    //     QByteArray ba = pack(CommandHandler::Command::PlayToggle, val);
    //     CommandHandler::Command c = unpack(ba,val2);
    //     qInfo()<<"unpacked= cmd=" << c << "val2="  <<val2;

    // }

    ~CommandHandler()
    {
        // delete m_ds;
    }

    QString packPayload(const QList<QVariant>& dataList)
    {
        QByteArray buffer;
        QDataStream out(&buffer, QIODevice::WriteOnly);

        for (const QVariant& data : dataList) {
            out << data; // QDataStream serializes QVariant, and QVariant serializes QMap
        }

        return QString::fromLatin1(buffer.toBase64());
    }

    // Function to unpack a list of QVariants, including maps
    QList<QVariant> unpackPayload(const QString& packedPayload)
    {
        QByteArray buffer = QByteArray::fromBase64(packedPayload.toLatin1());
        QDataStream in(&buffer, QIODevice::ReadOnly);

        QList<QVariant> unpackedData;
        while (!in.atEnd()) {
            QVariant data;
            in >> data; // Reads the next serialized object (could be a QMap, QString, int, etc.)
            unpackedData.append(data);
        }
        return unpackedData;
    }

    // template<typename T>
    QByteArray pack(const Command& cmd, const QString& value)
    {
        qInfo() << "ch->pack cmd=" << cmd << "val=" << value;


        QByteArray dataBuffer;
        QDataStream ds (&dataBuffer, QIODevice::ReadWrite);
        ds.setVersion(QDataStream::Qt_6_9);

        ds << static_cast<quint32>(cmd) << value;

        return dataBuffer;
    }


    // template<typename T>
    Command unpack(QByteArray& data, QString& value)
    {
        QByteArray localBuffer = data;
        QDataStream localStream(&localBuffer, QIODevice::ReadOnly);
        localStream.setVersion(QDataStream::Qt_6_9);

        Command cmd = Command::DefaultCmd; // Default value

        // Read from the local stream
        quint32 cmdValue;
        localStream >> cmdValue;
        cmd = static_cast<Command>(cmdValue);

        localStream >> value;

        qInfo() << "unpack: cmd:"<< static_cast<Command>(cmd)
                << "(val:" << cmdValue << ") data="<<value;

        return cmd;
    }


private:
    // QDataStream* m_ds;
    // QByteArray m_dataBuffer;
};

#endif // COMMANDHANDLER_H
