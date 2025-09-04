/********************************************************************************
** Form generated from reading UI file 'input_keyboardWoVCMZ.ui'
**
** Created by: Qt User Interface Compiler version 5.11.1
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef INPUT_KEYBOARDWOVCMZ_H
#define INPUT_KEYBOARDWOVCMZ_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QFrame>
#include <QtWidgets/QGridLayout>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QLabel>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_InputKeyboard
{
public:
    QVBoxLayout *verticalLayout;
    QFrame *displayFrame;
    QHBoxLayout *horizontalLayout;
    QSpacerItem *horizontalSpacer;
    QLabel *displayLabel;
    QSpacerItem *horizontalSpacer_2;
    QWidget *keyboardWidget;
    QGridLayout *gridLayout;
    QPushButton *btn1;
    QPushButton *btn2;
    QPushButton *btn3;
    QPushButton *btnBackspace;
    QPushButton *btn4;
    QPushButton *btn5;
    QPushButton *btn6;
    QPushButton *btnConfirm;
    QPushButton *btn7;
    QPushButton *btn8;
    QPushButton *btn9;
    QPushButton *btn0;
    QPushButton *btnReturn;
    QPushButton *btnClear;

    void setupUi(QWidget *InputKeyboard)
    {
        if (InputKeyboard->objectName().isEmpty())
            InputKeyboard->setObjectName(QStringLiteral("InputKeyboard"));
        InputKeyboard->resize(1024, 600);
        InputKeyboard->setMinimumSize(QSize(1024, 600));
        InputKeyboard->setMaximumSize(QSize(1024, 600));
        InputKeyboard->setStyleSheet(QLatin1String("QWidget {\n"
"    background-color: #2A2A2A;\n"
"}"));
        verticalLayout = new QVBoxLayout(InputKeyboard);
        verticalLayout->setSpacing(20);
        verticalLayout->setObjectName(QStringLiteral("verticalLayout"));
        verticalLayout->setContentsMargins(20, 20, 20, 20);
        displayFrame = new QFrame(InputKeyboard);
        displayFrame->setObjectName(QStringLiteral("displayFrame"));
        displayFrame->setMinimumSize(QSize(0, 120));
        displayFrame->setMaximumSize(QSize(16777215, 120));
        displayFrame->setStyleSheet(QLatin1String("QFrame {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 12px;\n"
"}"));
        displayFrame->setFrameShape(QFrame::StyledPanel);
        horizontalLayout = new QHBoxLayout(displayFrame);
        horizontalLayout->setSpacing(0);
        horizontalLayout->setObjectName(QStringLiteral("horizontalLayout"));
        horizontalLayout->setContentsMargins(20, 20, 20, 20);
        horizontalSpacer = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer);

        displayLabel = new QLabel(displayFrame);
        displayLabel->setObjectName(QStringLiteral("displayLabel"));
        displayLabel->setMinimumSize(QSize(300, 60));
        QFont font;
        font.setFamily(QStringLiteral("Courier New"));
        font.setPointSize(30);
        font.setBold(false);
        font.setWeight(50);
        displayLabel->setFont(font);
        displayLabel->setStyleSheet(QLatin1String("QLabel {\n"
"    color: #00FF88;\n"
"    padding: 0px 20px;\n"
"    border-bottom: 2px solid #00FF88;\n"
"}"));
        displayLabel->setAlignment(Qt::AlignCenter);

        horizontalLayout->addWidget(displayLabel);

        horizontalSpacer_2 = new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum);

        horizontalLayout->addItem(horizontalSpacer_2);


        verticalLayout->addWidget(displayFrame);

        keyboardWidget = new QWidget(InputKeyboard);
        keyboardWidget->setObjectName(QStringLiteral("keyboardWidget"));
        keyboardWidget->setStyleSheet(QStringLiteral(""));
        gridLayout = new QGridLayout(keyboardWidget);
        gridLayout->setSpacing(15);
        gridLayout->setObjectName(QStringLiteral("gridLayout"));
        gridLayout->setContentsMargins(0, 0, 0, 0);
        btn1 = new QPushButton(keyboardWidget);
        btn1->setObjectName(QStringLiteral("btn1"));
        btn1->setMinimumSize(QSize(0, 80));
        QFont font1;
        font1.setPointSize(20);
        btn1->setFont(font1);
        btn1->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn1, 0, 0, 1, 1);

        btn2 = new QPushButton(keyboardWidget);
        btn2->setObjectName(QStringLiteral("btn2"));
        btn2->setMinimumSize(QSize(0, 80));
        btn2->setFont(font1);
        btn2->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn2, 0, 1, 1, 1);

        btn3 = new QPushButton(keyboardWidget);
        btn3->setObjectName(QStringLiteral("btn3"));
        btn3->setMinimumSize(QSize(0, 80));
        btn3->setFont(font1);
        btn3->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn3, 0, 2, 1, 1);

        btnBackspace = new QPushButton(keyboardWidget);
        btnBackspace->setObjectName(QStringLiteral("btnBackspace"));
        btnBackspace->setMinimumSize(QSize(0, 80));
        QFont font2;
        font2.setPointSize(16);
        btnBackspace->setFont(font2);
        btnBackspace->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #E74C3C;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btnBackspace, 0, 3, 1, 1);

        btn4 = new QPushButton(keyboardWidget);
        btn4->setObjectName(QStringLiteral("btn4"));
        btn4->setMinimumSize(QSize(0, 80));
        btn4->setFont(font1);
        btn4->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn4, 1, 0, 1, 1);

        btn5 = new QPushButton(keyboardWidget);
        btn5->setObjectName(QStringLiteral("btn5"));
        btn5->setMinimumSize(QSize(0, 80));
        btn5->setFont(font1);
        btn5->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn5, 1, 1, 1, 1);

        btn6 = new QPushButton(keyboardWidget);
        btn6->setObjectName(QStringLiteral("btn6"));
        btn6->setMinimumSize(QSize(0, 80));
        btn6->setFont(font1);
        btn6->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn6, 1, 2, 1, 1);

        btnConfirm = new QPushButton(keyboardWidget);
        btnConfirm->setObjectName(QStringLiteral("btnConfirm"));
        QSizePolicy sizePolicy(QSizePolicy::Minimum, QSizePolicy::Expanding);
        sizePolicy.setHorizontalStretch(0);
        sizePolicy.setVerticalStretch(0);
        sizePolicy.setHeightForWidth(btnConfirm->sizePolicy().hasHeightForWidth());
        btnConfirm->setSizePolicy(sizePolicy);
        btnConfirm->setMinimumSize(QSize(0, 0));
        QFont font3;
        font3.setPointSize(18);
        btnConfirm->setFont(font3);
        btnConfirm->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #27AE60;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btnConfirm, 1, 3, 2, 1);

        btn7 = new QPushButton(keyboardWidget);
        btn7->setObjectName(QStringLiteral("btn7"));
        btn7->setMinimumSize(QSize(0, 80));
        btn7->setFont(font1);
        btn7->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn7, 2, 0, 1, 1);

        btn8 = new QPushButton(keyboardWidget);
        btn8->setObjectName(QStringLiteral("btn8"));
        btn8->setMinimumSize(QSize(0, 80));
        btn8->setFont(font1);
        btn8->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn8, 2, 1, 1, 1);

        btn9 = new QPushButton(keyboardWidget);
        btn9->setObjectName(QStringLiteral("btn9"));
        btn9->setMinimumSize(QSize(0, 80));
        btn9->setFont(font1);
        btn9->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn9, 2, 2, 1, 1);

        btn0 = new QPushButton(keyboardWidget);
        btn0->setObjectName(QStringLiteral("btn0"));
        btn0->setMinimumSize(QSize(0, 80));
        btn0->setFont(font1);
        btn0->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #FFFFFF;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btn0, 3, 0, 1, 2);

        btnReturn = new QPushButton(keyboardWidget);
        btnReturn->setObjectName(QStringLiteral("btnReturn"));
        btnReturn->setMinimumSize(QSize(0, 80));
        btnReturn->setFont(font2);
        btnReturn->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #4A90E2;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btnReturn, 3, 2, 1, 1);

        btnClear = new QPushButton(keyboardWidget);
        btnClear->setObjectName(QStringLiteral("btnClear"));
        btnClear->setMinimumSize(QSize(0, 80));
        btnClear->setFont(font2);
        btnClear->setStyleSheet(QLatin1String("QPushButton {\n"
"    background-color: #1A1A1A;\n"
"    border: 1px solid #333333;\n"
"    border-radius: 8px;\n"
"    color: #4A90E2;\n"
"}\n"
"QPushButton:pressed {\n"
"    background-color: #0A0A0A;\n"
"}"));

        gridLayout->addWidget(btnClear, 3, 3, 1, 1);


        verticalLayout->addWidget(keyboardWidget);


        retranslateUi(InputKeyboard);

        QMetaObject::connectSlotsByName(InputKeyboard);
    } // setupUi

    void retranslateUi(QWidget *InputKeyboard)
    {
        InputKeyboard->setWindowTitle(QApplication::translate("InputKeyboard", "\346\236\201\347\256\200\346\225\260\345\255\227\351\224\256\347\233\230", nullptr));
        displayLabel->setText(QString());
        btn1->setText(QApplication::translate("InputKeyboard", "1", nullptr));
        btn2->setText(QApplication::translate("InputKeyboard", "2", nullptr));
        btn3->setText(QApplication::translate("InputKeyboard", "3", nullptr));
        btnBackspace->setText(QApplication::translate("InputKeyboard", "\351\200\200\346\240\274", nullptr));
        btn4->setText(QApplication::translate("InputKeyboard", "4", nullptr));
        btn5->setText(QApplication::translate("InputKeyboard", "5", nullptr));
        btn6->setText(QApplication::translate("InputKeyboard", "6", nullptr));
        btnConfirm->setText(QApplication::translate("InputKeyboard", "\347\241\256\345\256\232", nullptr));
        btn7->setText(QApplication::translate("InputKeyboard", "7", nullptr));
        btn8->setText(QApplication::translate("InputKeyboard", "8", nullptr));
        btn9->setText(QApplication::translate("InputKeyboard", "9", nullptr));
        btn0->setText(QApplication::translate("InputKeyboard", "0", nullptr));
        btnReturn->setText(QApplication::translate("InputKeyboard", "\350\277\224\345\233\236", nullptr));
        btnClear->setText(QApplication::translate("InputKeyboard", "\346\270\205\347\251\272", nullptr));
    } // retranslateUi

};

namespace Ui {
    class InputKeyboard: public Ui_InputKeyboard {};
} // namespace Ui

QT_END_NAMESPACE

#endif // INPUT_KEYBOARDWOVCMZ_H
