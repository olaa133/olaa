#ifndef FURNITURE_H
#define FURNITURE_H
#include <QWidget>
#include <QPainter>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include "FuTcpServer.h"
#include "common.h"
class FurnitureWidget : public QWidget
{
    Q_OBJECT
public:
    FurnitureWidget(QWidget *parent = nullptr);
    ~FurnitureWidget();
    void paintEvent(QPaintEvent *event) override;
    // 厨房灯
    QLabel *kitchenLampLabel;
    QPushButton *kitchenLampButton;
    bool isKitchenLamp;
    // 油烟机
    QLabel *kitchenVentilatorLabel;
    QPushButton *kitchenVentilatorButton;
    int m_kitchenVentilatorLevel;
    // 餐厅灯
    QLabel *diningRoomLampLabel;
    QPushButton *diningRoomLampButton;
    bool isDiningRoomLamp;
    // 卫生间灯
    QLabel *toiletLampLabel;
    QPushButton *toiletLampButton;
    bool isToiletLamp;
    // 次卧灯
    QLabel *secondBedroomLampLabel;
    QPushButton *secondBedroomLampButton;
    bool isSecondBedroomLamp;
    // 书房灯
    QLabel *studyRoomLampLabel;
    QPushButton *studyRoomLampButton;
    bool isStudyRoomLamp;
    // 书房空调
    QLabel *studyRoomAirLabel;
    QPushButton *studyRoomAirButton;
    int m_studyRoomAirLevel;
    // 客厅灯
    QLabel *livingRoomLampLabel;
    QPushButton *livingRoomLampButton;
    bool isLivingRoomLamp;
    // 客厅空调
    QLabel *livingRoomAirLabel;
    QPushButton *livingRoomAirButton;
    int m_livingRoomAirLevel;
    // 客厅温湿度
    QLineEdit *livingRoomTempEdit;
    QLineEdit *livingRoomHumidityEdit;
    // 主卧灯
    QLabel *masterBedroomLampLabel;
    QPushButton *masterBedroomLampButton;
    bool isMasterBedroomLamp;
    // 主卧空调
    QLabel *masterBedroomAirLabel;
    QPushButton *masterBedroomAirButton;
    int m_masterBedroomAirLevel;
    // 主卧温湿度
    QLineEdit *masterRoomTempEdit;
    QLineEdit *masterRoomHumidityEdit;
    FuTcpServer *fuTcpServer;
    // UI同步刷新函数
    void kitchenLampAfter();
    void kitchenVentilatorAfter();
    void diningRoomLampAfter();
    void toiletLampAfter();
    void secondBedroomLampAfter();
    void studyRoomLampAfter();
    void studyRoomAirAfter();
    void livingRoomLampAfter();
    void livingRoomAirAfter();
    void masterBedroomLampAfter();
    void masterBedroomAirAfter();
    // 温湿度显示接口
    void setLivingRoomTemp(const QString &temp);
    void setLivingRoomHumidity(const QString &humidity);
    void setMasterRoomTemp(const QString &temp);
    void setMasterRoomHumidity(const QString &humidity);
public slots:
    void slot_kitchenLamp();
    void slot_kitchenVentilator();
    void slot_diningRoomLamp();
    void slot_toiletLamp();
    void slot_secondBedroomLamp();
    void slot_studyRoomLamp();
    void slot_studyRoomAir();
    void slot_livingRoomLamp();
    void slot_livingRoomAir();
    void slot_masterBedroomLamp();
    void slot_masterBedroomAir();
    void slot_livingRoomTemp();
    void slot_livingRoomHumidity();
    void slot_masterRoomTemp();
    void slot_masterRoomHumidity();
};
#endif
