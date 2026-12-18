QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# Engine header directories
INCLUDEPATH += $$PWD/../include
INCLUDEPATH += $$PWD/../src

SOURCES += \
    main.cpp \
    mainwindow.cpp \
    playbackworker.cpp \
    welcomewindow.cpp \
    $$PWD/../src/engine.cpp \
    $$PWD/../src/producer.cpp \
    $$PWD/../src/consumer.cpp \
    $$PWD/../src/decoder.cpp \
    $$PWD/../src/file_dialog.cpp \
    $$PWD/../src/keyboard_inp_controller.cpp \
    $$PWD/../src/ring_buffer.cpp

HEADERS += \
    ClickableWidget.h \
    mainwindow.h \
    playbackworker.h \
    welcomewindow.h \
    $$PWD/../include/engine.h \
    $$PWD/../include/AudioData.h \
    $$PWD/../include/PlaybackState.h \
    $$PWD/../include/extensions.h \
    $$PWD/../include/file_dialog.h \
    $$PWD/../include/helpers.h \
    $$PWD/../include/dr_mp3.h \
    $$PWD/../include/dr_wav.h \
    $$PWD/../src/producer.h \
    $$PWD/../src/consumer.h \
    $$PWD/../src/decoder.h \
    $$PWD/../src/keyboard_inp_controller.h \
    $$PWD/../src/ring_buffer.h \
    $$PWD/../src/constants.h

FORMS += \
    mainwindow.ui \
    welcomewindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    resource.qrc

# Windows COM and OLE libraries
win32-g++ {
    LIBS += -lole32
    LIBS += -luuid
    LIBS += -lshell32
}
