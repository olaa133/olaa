#ifndef COMMON_H
#define COMMON_H
namespace Common
{
    // 厨房灯
    const int kitchenLampOpen  = 110;
    const int kitchenLampClose = 111;
    // 厨房油烟机 0关 1低风 2高风
    const int kitchenVentilatorClose = 210;
    const int kitchenVentilatorOpen  = 211;
    const int kitchenVentilatorChange= 212;
    // 餐厅灯
    const int diningRoomLampOpen  = 120;
    const int diningRoomLampClose = 121;
    // 卫生间灯
    const int toiletLampOpen  = 130;
    const int toiletLampClose = 131;
    // 次卧灯
    const int secondBedroomLampOpen  = 140;
    const int secondBedroomLampClose = 141;
    // 书房灯
    const int studyRoomLampOpen  = 150;
    const int studyRoomLampClose = 151;
    // 书房空调
    const int studyRoomAirClose = 310;
    const int studyRoomAirOpen  = 311;
    const int studyRoomAirChange= 312;
    // 客厅灯
    const int livingRoomLampOpen  = 160;
    const int livingRoomLampClose = 161;
    // 客厅空调
    const int livingRoomAirClose = 320;
    const int livingRoomAirOpen  = 321;
    const int livingRoomAirChange= 322;
    // 主卧灯
    const int masterBedroomLampOpen  = 170;
    const int masterBedroomLampClose = 171;
    // 主卧空调
    const int masterBedAirClose = 330;
    const int masterBedAirOpen  = 331;
    const int masterBedAirChange= 332;
    // 温湿度查询
    const int livingRoomTemp    = 422;
    const int livingRoomHumidity= 423;
    const int masterRoomTemp    = 424;
    const int masterRoomHumidity= 425;
    // 音乐控制
    const int playMusic    = 501;
    const int pauseMusic   = 502;
    const int prevMusic    = 503;
    const int nextMusic    = 504;
}
#endif
