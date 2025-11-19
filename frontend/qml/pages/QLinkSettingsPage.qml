import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import GLinkXToolbox 1.0
import HuskarUI.Basic

HusWindow {
    id: rootSettingWindow
    width: 550
    height: 600
    minimumWidth: 550
    minimumHeight: 600
    title: qsTr('Setting')
    captionBar.showMinimizeButton: false
    captionBar.showMaximizeButton: false
    captionBar.winIconWidth: 22
    captionBar.winIconHeight: 22
    captionBar.winIconDelegate: Item {
        Image {
            width: 16
            height: 16
            anchors.centerIn: parent
            source: 'qrc:/GLinkXToolbox/icons/favicon.ico'
        }
    }
    captionBar.closeCallback: () => settingsLoader.visible = false;

    Component.onCompleted: {
        if (Qt.platform.os === 'windows') {
            if (setSpecialEffect(HusWindow.Win_MicaAlt)) return;
            if (setSpecialEffect(HusWindow.Win_Mica)) return;
            if (setSpecialEffect(HusWindow.Win_AcrylicMaterial)) return;
            if (setSpecialEffect(HusWindow.Win_DwmBlur)) return;
        } else if (Qt.platform.os === 'osx') {
            if (setSpecialEffect(HusWindow.Mac_BlurEffect)) return;
        }
    }

    Rectangle {
        id: settingBackground
        anchors.fill: contentSetting
        color: '#f5f5f5'
        opacity: 0.2
    }
    
    Item {
        id: contentSetting
        anchors.top: rootSettingWindow.captionBar.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        // TODO: 实现 QLinkSettingsPage 页面内容
        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 20

            Label {
                text: "QLinkSettingsPage 页面正在开发中..."
                font.pixelSize: 16
                Layout.alignment: Qt.AlignCenter
            }

            // 页面特定内容将在这里实现
        }


        Component.onCompleted: {
            console.log("QLinkSettingsPage 页面加载完成");
        }
    }

}