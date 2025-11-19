import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import GLinkXToolbox 1.0
import HuskarUI.Basic

Flickable {
    contentHeight: column.height
    ScrollBar.vertical: HusScrollBar { }

    Column {
        id: column
        width: parent.width - 15
        spacing: 30



        // TODO: 实现 QLinkSerialPage 页面内容
        ColumnLayout {
            anchors.margins: 20

            Label {
                text: "QLinkDataPage 页面正在开发中..."
                font.pixelSize: 16
                Layout.alignment: Qt.AlignCenter
            }

            QLinkDataChart {

            }
        }
    }

    Component.onCompleted: {
        console.log("QLinkDataPage 页面加载完成");
    }
}
