#-------------------------------------------------
#
# Project created by QtCreator 2026-07-15T09:09:08
#
#-------------------------------------------------

QT       += core gui network
QT       += core gui multimedia multimediawidgets widgets
QT += multimedia multimediawidgets
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets


TARGET = home
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += main.cpp\
        FurnitureWidget.cpp \
    FuTcpServer.cpp \
    manager.cpp \
    musicwidget.cpp \
    musicsendthread.cpp \
    camerawidget.cpp \
    tcpclientwidget.cpp \
    videoplaywidget.cpp \
    myvideowidget.cpp \
    mytext.cpp

HEADERS  += FurnitureWidget.h \
    common.h \
    FuTcpServer.h \
    manager.h \
    musicwidget.h \
    musicsendthread.h \
    camerawidget.h \
    tcpclientwidget.h \
    myvideowidget.h \
    videoPlayWidget \
    videoplaywidget.h \
    mytext.h
     LrcDelegate.h

RESOURCES += \
    src.qrc

DISTFILES += \
    children.jpg \
    timg (1).jfif \
    timg.jfif \
    岑宁儿 - 追光者.jpg \
    朝晖小公举 - 班得瑞 - 雪之梦.jpg \
    李健,孙俪 - 风吹麦浪.jpg \
    bfzn_001.png \
    bfzn_002.png \
    bfzn_003.png \
    bfzn_004.png \
    bfzn_005.png \
    bfzn_006.png \
    bfzn_007.png \
    children.png \
    choufeng.png \
    chushi.png \
    didang.png \
    gaodang.png \
    GEM邓紫棋 - 龙卷风.png \
    icon.png \
    last.png \
    minus.png \
    next.png \
    off.png \
    on.png \
    open.png \
    Pegboard Nerds - Disconnected.png \
    plus.png \
    power.png \
    Robert Miles - Children.png \
    smarthome.png \
    songfeng.png \
    sound0.png \
    sound1.png \
    sound2.png \
    sound3.png \
    start.png \
    stop.png \
    switch_off.png \
    switch_on.png \
    voice_close.png \
    voice_open.png \
    zhaoming.png \
    zhileng.png \
    zhire.png \
    岑宁儿 - 追光者.png \
    朝晖小公举 - 班得瑞 - 雪之梦.png \
    陈一发儿 - 童话镇.png \
    大壮 - 我们不一样.png \
    雷军 - Are You OK.png \
    李健,孙俪 - 风吹麦浪.png \
    杨宗纬,叶蓓 - 我们好像在哪见过.png \
    smartHome.ico \
    lrc/把回忆拼好给你 (Single Version) - 极端的杨 (V0).mp3 \
    lrc/宝藏挖掘机 - 《悬溺》Dj B Remix：So funny，Ya i ya i ya i ya i ya i ya  [mqms] (V0).mp3 \
    lrc/采风乐坊 - 蓄勢 ～ GEAR UP ～ (V0).mp3 \
    lrc/久石让 - あの夏へ (回到那个夏天) (V0).mp3 \
    lrc/GAI&大痒痒-哪吒.lrc \
    lrc/把回忆拼好给你 (Single Version) - 极端的杨.lrc \
    lrc/华语群星-有缘人.lrc \
    lrc/黄小喵&息夜&清茗&云出-吹梦到西洲.lrc \
    lrc/火箭少女101紫宁-云边.lrc \
    lrc/霍尊-千年之约.lrc \
    lrc/鞠婧祎&霍尊-平凡与伟大.lrc \
    lrc/鞠婧祎-青城山下白素贞.lrc \
    lrc/清沐-左手指月.lrc \
    lrc/群星-感谢每一个你.lrc \
    lrc/群星-我们携手并肩.lrc \
    lrc/群星-无名的你.lrc \
    lrc/苏辰吖-别知己（DJ版）.lrc \
    lrc/无限王者团-迎难而上.lrc \
    lrc/杨小壮&鹏鹏-让我欢喜让我忧.lrc \
    lrc/吟笑天-最甜情歌.lrc \
    lrc/张碧晨-今后我与自己流浪.lrc \
    lrc/张杰&张碧晨-只要平凡.lrc
