/********************************************************************************
** Form generated from reading UI file 'main_qtjishOK.ui'
**
** Created by: Qt User Interface Compiler version 5.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef MAIN_QTJISHOK_H
#define MAIN_QTJISHOK_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *mainLayout;
    QVBoxLayout *leftLayout;
    QWidget *videoGrid;
    QGridLayout *gridLayout;
    QFrame *videoFrame1;
    QVBoxLayout *video1Layout;
    QLabel *video1Label;
    QFrame *videoFrame2;
    QVBoxLayout *video2Layout;
    QLabel *video2Label;
    QFrame *videoFrame3;
    QVBoxLayout *video3Layout;
    QLabel *video3Label;
    QFrame *videoFrame4;
    QVBoxLayout *video4Layout;
    QLabel *video4Label;
    QFrame *bottomControl;
    QVBoxLayout *bottomLayout;
    QPushButton *minSizeBtn;
    QLabel *quickControlTitle;
    QHBoxLayout *numberButtonLayout;
    QPushButton *zeroBtn;
    QPushButton *oneBtn;
    QPushButton *twoBtn;
    QPushButton *threeBtn;
    QPushButton *fourBtn;
    QVBoxLayout *rightLayout;
    QFrame *measurementData;
    QVBoxLayout *measurementLayout;
    QHBoxLayout *distanceLayout;
    QLabel *distanceLabel;
    QSpacerItem *distanceSpacer;
    QLabel *distanceValue;
    QHBoxLayout *sizeLayout;
    QLabel *sizeLabel;
    QSpacerItem *sizeSpacer;
    QLabel *sizeValue;
    QFrame *electricalDisplay;
    QHBoxLayout *electricalLayout;
    QVBoxLayout *realtimeCurrentLayout;
    QLabel *realtimeCurrentLabel;
    QLabel *realtimeCurrentValue;
    QVBoxLayout *maxCurrentLayout;
    QLabel *maxCurrentLabel;
    QLabel *maxCurrentValue;
    QVBoxLayout *voltageLayout;
    QLabel *voltageLabel;
    QLabel *voltageValue;
    QVBoxLayout *realtimePowerLayout;
    QLabel *realtimePowerLabel;
    QLabel *realtimePowerValue;
    QVBoxLayout *maxPowerLayout;
    QLabel *maxPowerLabel;
    QLabel *maxPowerValue;
    QFrame *parameterControls;
    QVBoxLayout *parameterLayout;
    QHBoxLayout *infoLayout;
    QFrame *statusCard;
    QVBoxLayout *statusLayout;
    QLabel *statusLabel;
    QLabel *statusValue;
    QFrame *fpsCard;
    QVBoxLayout *fpsLayout;
    QLabel *fpsLabel;
    QLabel *fpsValue;
    QFrame *processTimeCard;
    QVBoxLayout *processTimeLayout;
    QLabel *processTimeLabel;
    QLabel *processTimeValue;
    QLabel *controlsTitle;
    QHBoxLayout *param1Layout;
    QLabel *param1Label;
    QLabel *param1Value;
    QSpacerItem *param1Spacer;
    QPushButton *param1EditBtn;
    QHBoxLayout *param2Layout;
    QLabel *param2Label;
    QLabel *param2Value;
    QSpacerItem *param2Spacer;
    QPushButton *param2EditBtn;
    QHBoxLayout *param3Layout;
    QLabel *param3Label;
    QLabel *param3Value;
    QSpacerItem *param3Spacer;
    QPushButton *param3EditBtn;
    QHBoxLayout *param4Layout;
    QLabel *param4Label;
    QLabel *param4Value;
    QSpacerItem *param4Spacer;
    QPushButton *param4EditBtn;
    QHBoxLayout *param5Layout;
    QLabel *param5Label;
    QLabel *param5Value;
    QSpacerItem *param5Spacer;
    QPushButton *param5EditBtn;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QStringLiteral("MainWindow"));
        MainWindow->resize(1024, 600);
        MainWindow->setMinimumSize(QSize(1024, 600));
        MainWindow->setMaximumSize(QSize(1024, 600));
        MainWindow->setStyleSheet(QString::fromUtf8("QMainWindow {\n"
"    background-color: #1a1a1a;\n"
"}\n"
"\n"
"QWidget {\n"
"    background-color: #1a1a1a;\n"
"    color: #ffffff;\n"
"}\n"
"\n"
"/* \350\247\206\351\242\221\345\256\271\345\231\250\346\240\267\345\274\217 */\n"
"QFrame#videoFrame1, QFrame#videoFrame2, QFrame#videoFrame3, QFrame#videoFrame4 {\n"
"    background-color: #2a2a2a;\n"
"    border: 2px solid #444;\n"
"    border-radius: 8px;\n"
"}\n"
"\n"
"/* \345\272\225\351\203\250\346\216\247\345\210\266\345\214\272\345\237\237 */\n"
"QFrame#bottomControl {\n"
"    background-color: #2a2a2a;\n"
"    border: 2px solid #444;\n"
"    border-radius: 8px;\n"
"}\n"
"\n"
"/* \344\277\241\346\201\257\345\215\241\347\211\207 */\n"
"QFrame#statusCard, QFrame#fpsCard, QFrame#processTimeCard {\n"
"    background-color: #1a1a1a;\n"
"    border: 1px solid #555;\n"
"    border-radius: 6px;\n"
"}\n"
"\n"
"/* \346\240\207\347\255\276\346\240\267\345\274\217 */\n"
"QLabel {\n"
"    color: #ffffff;\n"
"}\n"
"\n"
"QLabel#statusLabel, QLabel#fpsLabel, QLabel#process"
                        "TimeLabel {\n"
"    color: #999;\n"
"    font-size: 11px;\n"
"}\n"
"\n"
"QLabel#statusValue, QLabel#fpsValue, QLabel#processTimeValue {\n"
"    color: #00ff88;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \346\214\211\351\222\256\346\240\267\345\274\217 */\n"
"QPushButton {\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"    border: none;\n"
"    border-radius: 8px;\n"
"    padding: 10px;\n"
"}\n"
"\n"
"QPushButton#startBtn {\n"
"    background-color: #00ff88;\n"
"    color: #1a1a1a;\n"
"}\n"
"\n"
"QPushButton#startBtn:hover {\n"
"    background-color: #00e07a;\n"
"}\n"
"\n"
"QPushButton#resetBtn {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"}\n"
"\n"
"QPushButton#resetBtn:hover {\n"
"    background-color: #5a6268;\n"
"}\n"
"\n"
"QPushButton#switchBtn {\n"
"    background-color: #4dabf7;\n"
"    color: #ffffff;\n"
"}\n"
"\n"
"QPushButton#switchBtn:hover {\n"
"    background-color: #339af0;\n"
"}\n"
"\n"
"/* \345\277\253\346\215\267\346\216\247\345\210\266\346"
                        "\214\211\351\222\256\346\240\267\345\274\217 */\n"
"QPushButton#minSizeBtn {\n"
"    background-color: #00ff88;\n"
"    color: #1a1a1a;\n"
"    font-size: 14px;\n"
"    padding: 8px;\n"
"}\n"
"\n"
"QPushButton#minSizeBtn:hover {\n"
"    background-color: #00e07a;\n"
"}\n"
"\n"
"QPushButton#zeroBtn, QPushButton#oneBtn, QPushButton#twoBtn, QPushButton#threeBtn, QPushButton#fourBtn {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"    font-size: 14px;\n"
"    padding: 8px;\n"
"}\n"
"\n"
"QPushButton#zeroBtn:hover, QPushButton#oneBtn:hover, QPushButton#twoBtn:hover, QPushButton#threeBtn:hover, QPushButton#fourBtn:hover {\n"
"    background-color: #5a6268;\n"
"}\n"
"\n"
"/* \345\217\263\344\276\247\351\235\242\346\235\277\346\240\267\345\274\217 */\n"
"QFrame#measurementData, QFrame#electricalDisplay, QFrame#parameterControls {\n"
"    background-color: #2a2a2a;\n"
"    border: 2px solid #444;\n"
"    border-radius: 8px;\n"
"}\n"
"\n"
"/* \346\225\260\346\215\256\346\240\207\347\255\276 */\n"
"QLabel"
                        "#distanceLabel, QLabel#sizeLabel {\n"
"    color: #ccc;\n"
"    font-size: 14px;\n"
"}\n"
"\n"
"QLabel#distanceValue, QLabel#sizeValue {\n"
"    color: #00ff88;\n"
"    font-size: 20px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \347\224\265\346\260\224\345\217\202\346\225\260 */\n"
"QLabel#realtimeCurrentLabel, QLabel#maxCurrentLabel, QLabel#voltageLabel, QLabel#realtimePowerLabel, QLabel#maxPowerLabel {\n"
"    color: #999;\n"
"    font-size: 12px;\n"
"}\n"
"\n"
"QLabel#realtimeCurrentValue, QLabel#maxCurrentValue {\n"
"    color: #ff6b35;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#voltageValue {\n"
"    color: #4dabf7;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"QLabel#realtimePowerValue, QLabel#maxPowerValue {\n"
"    color: #f59f00;\n"
"    font-size: 16px;\n"
"    font-weight: bold;\n"
"}\n"
"\n"
"/* \345\217\202\346\225\260\346\240\207\347\255\276\346\240\267\345\274\217 */\n"
"QLabel#param1Label, QLabel#param2Label, QLabel#param3Label, QLabel#para"
                        "m4Label, QLabel#param5Label {\n"
"    color: #ccc;\n"
"    font-size: 13px;\n"
"}\n"
"\n"
"QLabel#param1Value, QLabel#param2Value, QLabel#param3Value, QLabel#param4Value, QLabel#param5Value {\n"
"    color: #00ff88;\n"
"    font-weight: bold;\n"
"    font-size: 14px;\n"
"    background-color: #1a1a1a;\n"
"    border: 1px solid #444;\n"
"    border-radius: 4px;\n"
"    padding: 4px 8px;\n"
"}\n"
"\n"
"/* \346\240\207\351\242\230 */\n"
"QLabel#controlsTitle {\n"
"    font-size: 14px;\n"
"    font-weight: bold;\n"
"    color: #fff;\n"
"}"));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QStringLiteral("centralwidget"));
        mainLayout = new QHBoxLayout(centralwidget);
        mainLayout->setSpacing(15);
        mainLayout->setObjectName(QStringLiteral("mainLayout"));
        mainLayout->setContentsMargins(10, 10, 10, 10);
        leftLayout = new QVBoxLayout();
        leftLayout->setSpacing(10);
        leftLayout->setObjectName(QStringLiteral("leftLayout"));
        videoGrid = new QWidget(centralwidget);
        videoGrid->setObjectName(QStringLiteral("videoGrid"));
        QSizePolicy sizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(3);
        sizePolicy.setHeightForWidth(videoGrid->sizePolicy().hasHeightForWidth());
        videoGrid->setSizePolicy(sizePolicy);
        gridLayout = new QGridLayout(videoGrid);
        gridLayout->setSpacing(8);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        videoFrame1 = new QFrame(videoGrid);
        videoFrame1->setObjectName(QStringLiteral("videoFrame1"));
        videoFrame1->setMinimumSize(QSize(200, 150));
        videoFrame1->setFrameShape(QFrame::StyledPanel);
        video1Layout = new QVBoxLayout(videoFrame1);
        video1Layout->setObjectName(QStringLiteral("video1Layout"));
        video1Label = new QLabel(videoFrame1);
        video1Label->setObjectName(QStringLiteral("video1Label"));
        video1Label->setAlignment(Qt::AlignCenter);

        video1Layout->addWidget(video1Label);


        gridLayout->addWidget(videoFrame1, 0, 0, 1, 1);

        videoFrame2 = new QFrame(videoGrid);
        videoFrame2->setObjectName(QStringLiteral("videoFrame2"));
        videoFrame2->setMinimumSize(QSize(200, 150));
        videoFrame2->setFrameShape(QFrame::StyledPanel);
        video2Layout = new QVBoxLayout(videoFrame2);
        video2Layout->setObjectName(QStringLiteral("video2Layout"));
        video2Label = new QLabel(videoFrame2);
        video2Label->setObjectName(QStringLiteral("video2Label"));
        video2Label->setAlignment(Qt::AlignCenter);

        video2Layout->addWidget(video2Label);


        gridLayout->addWidget(videoFrame2, 0, 1, 1, 1);

        videoFrame3 = new QFrame(videoGrid);
        videoFrame3->setObjectName(QStringLiteral("videoFrame3"));
        videoFrame3->setMinimumSize(QSize(200, 150));
        videoFrame3->setFrameShape(QFrame::StyledPanel);
        video3Layout = new QVBoxLayout(videoFrame3);
        video3Layout->setObjectName(QStringLiteral("video3Layout"));
        video3Label = new QLabel(videoFrame3);
        video3Label->setObjectName(QStringLiteral("video3Label"));
        video3Label->setAlignment(Qt::AlignCenter);

        video3Layout->addWidget(video3Label);


        gridLayout->addWidget(videoFrame3, 1, 0, 1, 1);

        videoFrame4 = new QFrame(videoGrid);
        videoFrame4->setObjectName(QStringLiteral("videoFrame4"));
        videoFrame4->setMinimumSize(QSize(200, 150));
        videoFrame4->setFrameShape(QFrame::StyledPanel);
        video4Layout = new QVBoxLayout(videoFrame4);
        video4Layout->setObjectName(QStringLiteral("video4Layout"));
        video4Label = new QLabel(videoFrame4);
        video4Label->setObjectName(QStringLiteral("video4Label"));
        video4Label->setAlignment(Qt::AlignCenter);

        video4Layout->addWidget(video4Label);


        gridLayout->addWidget(videoFrame4, 1, 1, 1, 1);


        leftLayout->addWidget(videoGrid);

        bottomControl = new QFrame(centralwidget);
        bottomControl->setObjectName(QStringLiteral("bottomControl"));
        QSizePolicy sizePolicy1(QSizePolicy::Expanding, QSizePolicy::Preferred);
        sizePolicy1.setHorizontalStretch(0);
        sizePolicy1.setVerticalStretch(1);
        sizePolicy1.setHeightForWidth(bottomControl->sizePolicy().hasHeightForWidth());
        bottomControl->setSizePolicy(sizePolicy1);
        bottomControl->setMinimumSize(QSize(0, 120));
        bottomControl->setMaximumSize(QSize(16777215, 150));
        bottomControl->setFrameShape(QFrame::StyledPanel);
        bottomLayout = new QVBoxLayout(bottomControl);
        bottomLayout->setSpacing(12);
        bottomLayout->setObjectName(QStringLiteral("bottomLayout"));
        bottomLayout->setContentsMargins(15, 15, 15, 15);
        minSizeBtn = new QPushButton(bottomControl);
        minSizeBtn->setObjectName(QStringLiteral("minSizeBtn"));
        minSizeBtn->setMinimumSize(QSize(0, 35));

        bottomLayout->addWidget(minSizeBtn);

        quickControlTitle = new QLabel(bottomControl);
        quickControlTitle->setObjectName(QStringLiteral("quickControlTitle"));
        quickControlTitle->setStyleSheet(QLatin1String("font-size: 16px;\n"
"font-weight: bold;\n"
"color: #ffffff;"));
        quickControlTitle->setAlignment(Qt::AlignCenter);

        bottomLayout->addWidget(quickControlTitle);

        numberButtonLayout = new QHBoxLayout();
        numberButtonLayout->setSpacing(10);
        numberButtonLayout->setObjectName(QStringLiteral("numberButtonLayout"));
        zeroBtn = new QPushButton(bottomControl);
        zeroBtn->setObjectName(QStringLiteral("zeroBtn"));
        zeroBtn->setMinimumSize(QSize(0, 35));

        numberButtonLayout->addWidget(zeroBtn);

        oneBtn = new QPushButton(bottomControl);
        oneBtn->setObjectName(QStringLiteral("oneBtn"));
        oneBtn->setMinimumSize(QSize(0, 35));

        numberButtonLayout->addWidget(oneBtn);

        twoBtn = new QPushButton(bottomControl);
        twoBtn->setObjectName(QStringLiteral("twoBtn"));
        twoBtn->setMinimumSize(QSize(0, 35));

        numberButtonLayout->addWidget(twoBtn);

        threeBtn = new QPushButton(bottomControl);
        threeBtn->setObjectName(QStringLiteral("threeBtn"));
        threeBtn->setMinimumSize(QSize(0, 35));

        numberButtonLayout->addWidget(threeBtn);

        fourBtn = new QPushButton(bottomControl);
        fourBtn->setObjectName(QStringLiteral("fourBtn"));
        fourBtn->setMinimumSize(QSize(0, 35));

        numberButtonLayout->addWidget(fourBtn);


        bottomLayout->addLayout(numberButtonLayout);


        leftLayout->addWidget(bottomControl);

        leftLayout->setStretch(0, 3);
        leftLayout->setStretch(1, 1);

        mainLayout->addLayout(leftLayout);

        rightLayout = new QVBoxLayout();
        rightLayout->setSpacing(12);
        rightLayout->setObjectName(QStringLiteral("rightLayout"));
        measurementData = new QFrame(centralwidget);
        measurementData->setObjectName(QStringLiteral("measurementData"));
        QSizePolicy sizePolicy2(QSizePolicy::Fixed, QSizePolicy::Preferred);
        sizePolicy2.setHorizontalStretch(0);
        sizePolicy2.setVerticalStretch(0);
        sizePolicy2.setHeightForWidth(measurementData->sizePolicy().hasHeightForWidth());
        measurementData->setSizePolicy(sizePolicy2);
        measurementData->setMinimumSize(QSize(350, 80));
        measurementData->setMaximumSize(QSize(280, 120));
        measurementData->setFrameShape(QFrame::StyledPanel);
        measurementLayout = new QVBoxLayout(measurementData);
        measurementLayout->setSpacing(10);
        measurementLayout->setObjectName(QStringLiteral("measurementLayout"));
        measurementLayout->setContentsMargins(12, 12, 12, 12);
        distanceLayout = new QHBoxLayout();
        distanceLayout->setObjectName(QStringLiteral("distanceLayout"));
        distanceLabel = new QLabel(measurementData);
        distanceLabel->setObjectName(QStringLiteral("distanceLabel"));

        distanceLayout->addWidget(distanceLabel);

        distanceSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        distanceLayout->addItem(distanceSpacer);

        distanceValue = new QLabel(measurementData);
        distanceValue->setObjectName(QStringLiteral("distanceValue"));

        distanceLayout->addWidget(distanceValue);


        measurementLayout->addLayout(distanceLayout);

        sizeLayout = new QHBoxLayout();
        sizeLayout->setObjectName(QStringLiteral("sizeLayout"));
        sizeLabel = new QLabel(measurementData);
        sizeLabel->setObjectName(QStringLiteral("sizeLabel"));

        sizeLayout->addWidget(sizeLabel);

        sizeSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        sizeLayout->addItem(sizeSpacer);

        sizeValue = new QLabel(measurementData);
        sizeValue->setObjectName(QStringLiteral("sizeValue"));

        sizeLayout->addWidget(sizeValue);


        measurementLayout->addLayout(sizeLayout);


        rightLayout->addWidget(measurementData);

        electricalDisplay = new QFrame(centralwidget);
        electricalDisplay->setObjectName(QStringLiteral("electricalDisplay"));
        electricalDisplay->setMinimumSize(QSize(0, 80));
        electricalDisplay->setMaximumSize(QSize(16777215, 100));
        electricalDisplay->setFrameShape(QFrame::StyledPanel);
        electricalLayout = new QHBoxLayout(electricalDisplay);
        electricalLayout->setSpacing(10);
        electricalLayout->setObjectName(QStringLiteral("electricalLayout"));
        electricalLayout->setContentsMargins(12, 12, 12, 12);
        realtimeCurrentLayout = new QVBoxLayout();
        realtimeCurrentLayout->setSpacing(4);
        realtimeCurrentLayout->setObjectName(QStringLiteral("realtimeCurrentLayout"));
        realtimeCurrentLabel = new QLabel(electricalDisplay);
        realtimeCurrentLabel->setObjectName(QStringLiteral("realtimeCurrentLabel"));
        realtimeCurrentLabel->setAlignment(Qt::AlignCenter);

        realtimeCurrentLayout->addWidget(realtimeCurrentLabel);

        realtimeCurrentValue = new QLabel(electricalDisplay);
        realtimeCurrentValue->setObjectName(QStringLiteral("realtimeCurrentValue"));
        realtimeCurrentValue->setAlignment(Qt::AlignCenter);

        realtimeCurrentLayout->addWidget(realtimeCurrentValue);


        electricalLayout->addLayout(realtimeCurrentLayout);

        maxCurrentLayout = new QVBoxLayout();
        maxCurrentLayout->setSpacing(4);
        maxCurrentLayout->setObjectName(QStringLiteral("maxCurrentLayout"));
        maxCurrentLabel = new QLabel(electricalDisplay);
        maxCurrentLabel->setObjectName(QStringLiteral("maxCurrentLabel"));
        maxCurrentLabel->setAlignment(Qt::AlignCenter);

        maxCurrentLayout->addWidget(maxCurrentLabel);

        maxCurrentValue = new QLabel(electricalDisplay);
        maxCurrentValue->setObjectName(QStringLiteral("maxCurrentValue"));
        maxCurrentValue->setAlignment(Qt::AlignCenter);

        maxCurrentLayout->addWidget(maxCurrentValue);


        electricalLayout->addLayout(maxCurrentLayout);

        voltageLayout = new QVBoxLayout();
        voltageLayout->setSpacing(4);
        voltageLayout->setObjectName(QStringLiteral("voltageLayout"));
        voltageLabel = new QLabel(electricalDisplay);
        voltageLabel->setObjectName(QStringLiteral("voltageLabel"));
        voltageLabel->setAlignment(Qt::AlignCenter);

        voltageLayout->addWidget(voltageLabel);

        voltageValue = new QLabel(electricalDisplay);
        voltageValue->setObjectName(QStringLiteral("voltageValue"));
        voltageValue->setAlignment(Qt::AlignCenter);

        voltageLayout->addWidget(voltageValue);


        electricalLayout->addLayout(voltageLayout);

        realtimePowerLayout = new QVBoxLayout();
        realtimePowerLayout->setSpacing(4);
        realtimePowerLayout->setObjectName(QStringLiteral("realtimePowerLayout"));
        realtimePowerLabel = new QLabel(electricalDisplay);
        realtimePowerLabel->setObjectName(QStringLiteral("realtimePowerLabel"));
        realtimePowerLabel->setAlignment(Qt::AlignCenter);

        realtimePowerLayout->addWidget(realtimePowerLabel);

        realtimePowerValue = new QLabel(electricalDisplay);
        realtimePowerValue->setObjectName(QStringLiteral("realtimePowerValue"));
        realtimePowerValue->setAlignment(Qt::AlignCenter);

        realtimePowerLayout->addWidget(realtimePowerValue);


        electricalLayout->addLayout(realtimePowerLayout);

        maxPowerLayout = new QVBoxLayout();
        maxPowerLayout->setSpacing(4);
        maxPowerLayout->setObjectName(QStringLiteral("maxPowerLayout"));
        maxPowerLabel = new QLabel(electricalDisplay);
        maxPowerLabel->setObjectName(QStringLiteral("maxPowerLabel"));
        maxPowerLabel->setAlignment(Qt::AlignCenter);

        maxPowerLayout->addWidget(maxPowerLabel);

        maxPowerValue = new QLabel(electricalDisplay);
        maxPowerValue->setObjectName(QStringLiteral("maxPowerValue"));
        maxPowerValue->setAlignment(Qt::AlignCenter);

        maxPowerLayout->addWidget(maxPowerValue);


        electricalLayout->addLayout(maxPowerLayout);


        rightLayout->addWidget(electricalDisplay);

        parameterControls = new QFrame(centralwidget);
        parameterControls->setObjectName(QStringLiteral("parameterControls"));
        QSizePolicy sizePolicy3(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy3.setHorizontalStretch(0);
        sizePolicy3.setVerticalStretch(1);
        sizePolicy3.setHeightForWidth(parameterControls->sizePolicy().hasHeightForWidth());
        parameterControls->setSizePolicy(sizePolicy3);
        parameterControls->setMinimumSize(QSize(0, 300));
        parameterControls->setFrameShape(QFrame::StyledPanel);
        parameterLayout = new QVBoxLayout(parameterControls);
        parameterLayout->setSpacing(15);
        parameterLayout->setObjectName(QStringLiteral("parameterLayout"));
        parameterLayout->setContentsMargins(12, 12, 12, 12);
        infoLayout = new QHBoxLayout();
        infoLayout->setSpacing(15);
        infoLayout->setObjectName(QStringLiteral("infoLayout"));
        statusCard = new QFrame(parameterControls);
        statusCard->setObjectName(QStringLiteral("statusCard"));
        statusCard->setMaximumSize(QSize(16777215, 60));
        statusCard->setFrameShape(QFrame::StyledPanel);
        statusLayout = new QVBoxLayout(statusCard);
        statusLayout->setSpacing(4);
        statusLayout->setObjectName(QStringLiteral("statusLayout"));
        statusLayout->setContentsMargins(10, 10, 10, 10);
        statusLabel = new QLabel(statusCard);
        statusLabel->setObjectName(QStringLiteral("statusLabel"));
        statusLabel->setAlignment(Qt::AlignCenter);

        statusLayout->addWidget(statusLabel);

        statusValue = new QLabel(statusCard);
        statusValue->setObjectName(QStringLiteral("statusValue"));
        statusValue->setAlignment(Qt::AlignCenter);

        statusLayout->addWidget(statusValue);


        infoLayout->addWidget(statusCard);

        fpsCard = new QFrame(parameterControls);
        fpsCard->setObjectName(QStringLiteral("fpsCard"));
        fpsCard->setMaximumSize(QSize(16777215, 60));
        fpsCard->setFrameShape(QFrame::StyledPanel);
        fpsLayout = new QVBoxLayout(fpsCard);
        fpsLayout->setSpacing(4);
        fpsLayout->setObjectName(QStringLiteral("fpsLayout"));
        fpsLayout->setContentsMargins(10, 10, 10, 10);
        fpsLabel = new QLabel(fpsCard);
        fpsLabel->setObjectName(QStringLiteral("fpsLabel"));
        fpsLabel->setAlignment(Qt::AlignCenter);

        fpsLayout->addWidget(fpsLabel);

        fpsValue = new QLabel(fpsCard);
        fpsValue->setObjectName(QStringLiteral("fpsValue"));
        fpsValue->setAlignment(Qt::AlignCenter);

        fpsLayout->addWidget(fpsValue);


        infoLayout->addWidget(fpsCard);

        processTimeCard = new QFrame(parameterControls);
        processTimeCard->setObjectName(QStringLiteral("processTimeCard"));
        processTimeCard->setMaximumSize(QSize(16777215, 60));
        processTimeCard->setFrameShape(QFrame::StyledPanel);
        processTimeLayout = new QVBoxLayout(processTimeCard);
        processTimeLayout->setSpacing(4);
        processTimeLayout->setObjectName(QStringLiteral("processTimeLayout"));
        processTimeLayout->setContentsMargins(10, 10, 10, 10);
        processTimeLabel = new QLabel(processTimeCard);
        processTimeLabel->setObjectName(QStringLiteral("processTimeLabel"));
        processTimeLabel->setAlignment(Qt::AlignCenter);

        processTimeLayout->addWidget(processTimeLabel);

        processTimeValue = new QLabel(processTimeCard);
        processTimeValue->setObjectName(QStringLiteral("processTimeValue"));
        processTimeValue->setAlignment(Qt::AlignCenter);

        processTimeLayout->addWidget(processTimeValue);


        infoLayout->addWidget(processTimeCard);


        parameterLayout->addLayout(infoLayout);

        controlsTitle = new QLabel(parameterControls);
        controlsTitle->setObjectName(QStringLiteral("controlsTitle"));
        QSizePolicy sizePolicy4(QSizePolicy::Preferred, QSizePolicy::Expanding);
        sizePolicy4.setHorizontalStretch(0);
        sizePolicy4.setVerticalStretch(0);
        sizePolicy4.setHeightForWidth(controlsTitle->sizePolicy().hasHeightForWidth());
        controlsTitle->setSizePolicy(sizePolicy4);
        controlsTitle->setMaximumSize(QSize(16777215, 30));
        controlsTitle->setAlignment(Qt::AlignCenter);

        parameterLayout->addWidget(controlsTitle);

        param1Layout = new QHBoxLayout();
        param1Layout->setSpacing(10);
        param1Layout->setObjectName(QStringLiteral("param1Layout"));
        param1Label = new QLabel(parameterControls);
        param1Label->setObjectName(QStringLiteral("param1Label"));
        param1Label->setMinimumSize(QSize(80, 0));

        param1Layout->addWidget(param1Label);

        param1Value = new QLabel(parameterControls);
        param1Value->setObjectName(QStringLiteral("param1Value"));
        param1Value->setMinimumSize(QSize(60, 0));
        param1Value->setAlignment(Qt::AlignCenter);

        param1Layout->addWidget(param1Value);

        param1Spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        param1Layout->addItem(param1Spacer);

        param1EditBtn = new QPushButton(parameterControls);
        param1EditBtn->setObjectName(QStringLiteral("param1EditBtn"));
        param1EditBtn->setMinimumSize(QSize(60, 30));
        param1EditBtn->setMaximumSize(QSize(60, 30));
        param1EditBtn->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"    font-size: 13px;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #5a6268;\n"
"}"));

        param1Layout->addWidget(param1EditBtn);


        parameterLayout->addLayout(param1Layout);

        param2Layout = new QHBoxLayout();
        param2Layout->setSpacing(10);
        param2Layout->setObjectName(QStringLiteral("param2Layout"));
        param2Label = new QLabel(parameterControls);
        param2Label->setObjectName(QStringLiteral("param2Label"));
        param2Label->setMinimumSize(QSize(80, 0));

        param2Layout->addWidget(param2Label);

        param2Value = new QLabel(parameterControls);
        param2Value->setObjectName(QStringLiteral("param2Value"));
        param2Value->setMinimumSize(QSize(60, 0));
        param2Value->setAlignment(Qt::AlignCenter);

        param2Layout->addWidget(param2Value);

        param2Spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        param2Layout->addItem(param2Spacer);

        param2EditBtn = new QPushButton(parameterControls);
        param2EditBtn->setObjectName(QStringLiteral("param2EditBtn"));
        param2EditBtn->setMinimumSize(QSize(60, 30));
        param2EditBtn->setMaximumSize(QSize(60, 30));
        param2EditBtn->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"    font-size: 13px;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #5a6268;\n"
"}"));

        param2Layout->addWidget(param2EditBtn);


        parameterLayout->addLayout(param2Layout);

        param3Layout = new QHBoxLayout();
        param3Layout->setSpacing(10);
        param3Layout->setObjectName(QStringLiteral("param3Layout"));
        param3Label = new QLabel(parameterControls);
        param3Label->setObjectName(QStringLiteral("param3Label"));
        param3Label->setMinimumSize(QSize(80, 0));

        param3Layout->addWidget(param3Label);

        param3Value = new QLabel(parameterControls);
        param3Value->setObjectName(QStringLiteral("param3Value"));
        param3Value->setMinimumSize(QSize(60, 0));
        param3Value->setAlignment(Qt::AlignCenter);

        param3Layout->addWidget(param3Value);

        param3Spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        param3Layout->addItem(param3Spacer);

        param3EditBtn = new QPushButton(parameterControls);
        param3EditBtn->setObjectName(QStringLiteral("param3EditBtn"));
        param3EditBtn->setMinimumSize(QSize(60, 30));
        param3EditBtn->setMaximumSize(QSize(60, 30));
        param3EditBtn->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"    font-size: 13px;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #5a6268;\n"
"}"));

        param3Layout->addWidget(param3EditBtn);


        parameterLayout->addLayout(param3Layout);

        param4Layout = new QHBoxLayout();
        param4Layout->setSpacing(10);
        param4Layout->setObjectName(QStringLiteral("param4Layout"));
        param4Label = new QLabel(parameterControls);
        param4Label->setObjectName(QStringLiteral("param4Label"));
        param4Label->setMinimumSize(QSize(80, 0));

        param4Layout->addWidget(param4Label);

        param4Value = new QLabel(parameterControls);
        param4Value->setObjectName(QStringLiteral("param4Value"));
        param4Value->setMinimumSize(QSize(60, 0));
        param4Value->setAlignment(Qt::AlignCenter);

        param4Layout->addWidget(param4Value);

        param4Spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        param4Layout->addItem(param4Spacer);

        param4EditBtn = new QPushButton(parameterControls);
        param4EditBtn->setObjectName(QStringLiteral("param4EditBtn"));
        param4EditBtn->setMinimumSize(QSize(60, 30));
        param4EditBtn->setMaximumSize(QSize(60, 30));
        param4EditBtn->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"    font-size: 13px;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #5a6268;\n"
"}"));

        param4Layout->addWidget(param4EditBtn);


        parameterLayout->addLayout(param4Layout);

        param5Layout = new QHBoxLayout();
        param5Layout->setSpacing(10);
        param5Layout->setObjectName(QStringLiteral("param5Layout"));
        param5Label = new QLabel(parameterControls);
        param5Label->setObjectName(QStringLiteral("param5Label"));
        param5Label->setMinimumSize(QSize(80, 0));

        param5Layout->addWidget(param5Label);

        param5Value = new QLabel(parameterControls);
        param5Value->setObjectName(QStringLiteral("param5Value"));
        param5Value->setMinimumSize(QSize(60, 0));
        param5Value->setAlignment(Qt::AlignCenter);

        param5Layout->addWidget(param5Value);

        param5Spacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        param5Layout->addItem(param5Spacer);

        param5EditBtn = new QPushButton(parameterControls);
        param5EditBtn->setObjectName(QStringLiteral("param5EditBtn"));
        param5EditBtn->setMinimumSize(QSize(60, 30));
        param5EditBtn->setMaximumSize(QSize(60, 30));
        param5EditBtn->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #495057;\n"
"    color: #ffffff;\n"
"    font-size: 13px;\n"
"    padding: 5px;\n"
"}\n"
"\n"
"QPushButton:hover {\n"
"    background-color: #5a6268;\n"
"}"));

        param5Layout->addWidget(param5EditBtn);


        parameterLayout->addLayout(param5Layout);


        rightLayout->addWidget(parameterControls);


        mainLayout->addLayout(rightLayout);

        mainLayout->setStretch(0, 2);
        mainLayout->setStretch(1, 1);
        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QApplication::translate("MainWindow", "\345\215\225\347\233\256\350\247\206\350\247\211\346\265\213\351\207\217\350\243\205\347\275\256", nullptr));
        video1Label->setText(QApplication::translate("MainWindow", "\345\216\237\345\247\213\347\224\273\351\235\242", nullptr));
        video2Label->setText(QApplication::translate("MainWindow", "\345\244\204\347\220\206\347\224\273\351\235\242", nullptr));
        video3Label->setText(QApplication::translate("MainWindow", "\350\276\271\347\274\230\346\243\200\346\265\213", nullptr));
        video4Label->setText(QApplication::translate("MainWindow", "\347\251\272\347\224\273\351\235\242", nullptr));
        minSizeBtn->setText(QApplication::translate("MainWindow", "\350\257\206\345\210\253\346\234\200\345\260\217\350\276\271\351\225\277", nullptr));
        quickControlTitle->setText(QApplication::translate("MainWindow", "\345\277\253\346\215\267\346\216\247\345\210\266", nullptr));
        zeroBtn->setText(QApplication::translate("MainWindow", "\351\233\266", nullptr));
        oneBtn->setText(QApplication::translate("MainWindow", "\344\270\200", nullptr));
        twoBtn->setText(QApplication::translate("MainWindow", "\344\272\214", nullptr));
        threeBtn->setText(QApplication::translate("MainWindow", "\344\270\211", nullptr));
        fourBtn->setText(QApplication::translate("MainWindow", "\345\233\233", nullptr));
        distanceLabel->setText(QApplication::translate("MainWindow", "\350\267\235\347\246\273 D:", nullptr));
        distanceValue->setText(QApplication::translate("MainWindow", "125.6 mm", nullptr));
        sizeLabel->setText(QApplication::translate("MainWindow", "\347\211\251\344\275\223\350\276\271\351\225\277 X:", nullptr));
        sizeValue->setText(QApplication::translate("MainWindow", "45.2 mm", nullptr));
        realtimeCurrentLabel->setText(QApplication::translate("MainWindow", "\345\256\236\346\227\266\347\224\265\346\265\201", nullptr));
        realtimeCurrentValue->setText(QApplication::translate("MainWindow", "2.35A", nullptr));
        maxCurrentLabel->setText(QApplication::translate("MainWindow", "\346\234\200\345\244\247\347\224\265\346\265\201", nullptr));
        maxCurrentValue->setText(QApplication::translate("MainWindow", "3.15A", nullptr));
        voltageLabel->setText(QApplication::translate("MainWindow", "\347\224\265\345\216\213", nullptr));
        voltageValue->setText(QApplication::translate("MainWindow", "12.0V", nullptr));
        realtimePowerLabel->setText(QApplication::translate("MainWindow", "\345\256\236\346\227\266\345\212\237\347\216\207", nullptr));
        realtimePowerValue->setText(QApplication::translate("MainWindow", "28.2W", nullptr));
        maxPowerLabel->setText(QApplication::translate("MainWindow", "\346\234\200\345\244\247\345\212\237\347\216\207", nullptr));
        maxPowerValue->setText(QApplication::translate("MainWindow", "37.8W", nullptr));
        statusLabel->setText(QApplication::translate("MainWindow", "\347\212\266\346\200\201", nullptr));
        statusValue->setText(QApplication::translate("MainWindow", "\346\234\200\345\260\217\350\276\271\351\225\277\346\250\241\345\274\217", nullptr));
        fpsLabel->setText(QApplication::translate("MainWindow", "\345\270\247\347\216\207", nullptr));
        fpsValue->setText(QApplication::translate("MainWindow", "30 FPS", nullptr));
        processTimeLabel->setText(QApplication::translate("MainWindow", "\345\244\204\347\220\206\346\227\266\351\227\264", nullptr));
        processTimeValue->setText(QApplication::translate("MainWindow", "12ms", nullptr));
        controlsTitle->setText(QApplication::translate("MainWindow", "\345\217\202\346\225\260\346\216\247\345\210\266", nullptr));
        param1Label->setText(QApplication::translate("MainWindow", "\345\217\202\346\225\2601", nullptr));
        param1Value->setText(QApplication::translate("MainWindow", "-1", nullptr));
        param1EditBtn->setText(QApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
        param2Label->setText(QApplication::translate("MainWindow", "\345\217\202\346\225\2602", nullptr));
        param2Value->setText(QApplication::translate("MainWindow", "-1", nullptr));
        param2EditBtn->setText(QApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
        param3Label->setText(QApplication::translate("MainWindow", "\345\217\202\346\225\2603", nullptr));
        param3Value->setText(QApplication::translate("MainWindow", "-1", nullptr));
        param3EditBtn->setText(QApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
        param4Label->setText(QApplication::translate("MainWindow", "\345\217\202\346\225\2604", nullptr));
        param4Value->setText(QApplication::translate("MainWindow", "-1", nullptr));
        param4EditBtn->setText(QApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
        param5Label->setText(QApplication::translate("MainWindow", "\345\217\202\346\225\2605", nullptr));
        param5Value->setText(QApplication::translate("MainWindow", "-1", nullptr));
        param5EditBtn->setText(QApplication::translate("MainWindow", "\344\277\256\346\224\271", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // MAIN_QTJISHOK_H
