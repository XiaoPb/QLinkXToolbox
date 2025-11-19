import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import GLinkXToolbox 1.0
import HuskarUI.Basic

Flickable {
    // 串口控制器实例
    QLinkSerialController {
        id: serialController
    }
    contentHeight: column.height
    ScrollBar.vertical: HusScrollBar { }

    Column {
        id: column
        width: parent.width - 15
        spacing: 30

        // 串口连接状态显示
        HusRectangle {
            width: parent.width
            height: 60
            radius: 8
            color: serialController.isConnected ? "#e8f5e8" : "#f5f5f5"
            border.color: serialController.isConnected ? "#4caf50" : "#e0e0e0"
            border.width: 1

            RowLayout {
                anchors.fill: parent
                anchors.margins: 10

                HusRectangle {
                    width: 12
                    height: 12
                    radius: 6
                    color: serialController.isConnected ? "#4caf50" : "#f44336"
                    Layout.alignment: Qt.AlignVCenter
                }

                Label {
                    text: serialController.isConnected ? "串口已连接" : "串口未连接"
                    font.pixelSize: 16
                    font.bold: true
                    color: serialController.isConnected ? "#2e7d32" : "#757575"
                    Layout.alignment: Qt.AlignVCenter
                }

                Item { Layout.fillWidth: true }

                HusButton {
                    id: connectButton
                    text: serialController.isConnected ? "断开连接" : "连接串口"
                    type: serialController.isConnected ? HusButton.Type_Outlined : HusButton.Type_Primary
                    onClicked: {
                        if (serialController.isConnected) {
                            serialController.disconnectSerial();
                        } else {
                            serialController.connectSerial();
                        }
                    }
                    Layout.alignment: Qt.AlignVCenter
                }
            }
        }

        // 串口参数设置
        HusCard {
            title: "串口参数"
            width: parent.width
            Layout.fillWidth: true
            color: 'transparent'
            bodyDelegate:
                Item{
                height: 160
            GridLayout {
                anchors.fill: parent
                anchors.margins: 10
                columns: 4
                columnSpacing: 20
                rowSpacing: 15

                // 串口选择
                Label { text: "串口:"; Layout.alignment: Qt.AlignRight }
                HusSelect {
                    id: portComboBox
                    editable: false
                    showToolTip: true
                    colorBg: 'transparent'
                    model: {
                        var ports = [];
                        for (var i = 0; i < serialController.availablePorts.length; i++) {
                            ports.push({
                                value: serialController.availablePorts[i],
                                label: serialController.availablePorts[i]
                            });
                        }
                        return ports;
                    }
                    currentIndex: serialController.portIndex
                    onCurrentIndexChanged: serialController.portIndex = currentIndex
                    Layout.fillWidth: true
                }

                // 波特率
                Label { text: "波特率:"; Layout.alignment: Qt.AlignRight }
                HusSelect {
                    id: baudRateComboBox
                    editable: false
                    showToolTip: true
                    colorBg: 'transparent'
                    model: [
                        { value: 9600, label: "9600" },
                        { value: 19200, label: "19200" },
                        { value: 38400, label: "38400" },
                        { value: 57600, label: "57600" },
                        { value: 115200, label: "115200" },
                        { value: 230400, label: "230400" },
                        { value: 460800, label: "460800" },
                        { value: 921600, label: "921600" }
                    ]
                    currentIndex: 4 // 115200
                    onCurrentIndexChanged: serialController.baudRate = model[currentIndex].value
                    Layout.fillWidth: true
                }

                // 数据位
                Label { text: "数据位:"; Layout.alignment: Qt.AlignRight }
                HusSelect {
                    id: dataBitsComboBox
                    editable: false
                    showToolTip: true
                    colorBg: 'transparent'
                    model: [
                        { value: 5, label: "5" },
                        { value: 6, label: "6" },
                        { value: 7, label: "7" },
                        { value: 8, label: "8" }
                    ]
                    currentIndex: 3 // 8
                    onCurrentIndexChanged: serialController.dataBits = model[currentIndex].value
                    Layout.fillWidth: true
                }

                // 停止位
                Label { text: "停止位:"; Layout.alignment: Qt.AlignRight }
                HusSelect {
                    id: stopBitsComboBox
                    editable: false
                    showToolTip: true
                    colorBg: 'transparent'
                    model: [
                        { value: 1.0, label: "1" },
                        { value: 1.5, label: "1.5" },
                        { value: 2.0, label: "2" }
                    ]
                    currentIndex: 0 // 1
                    onCurrentIndexChanged: serialController.stopBits = model[currentIndex].value
                    Layout.fillWidth: true
                }

                // 校验位
                Label { text: "校验位:"; Layout.alignment: Qt.AlignRight }
                HusSelect {
                    id: parityComboBox
                    editable: false
                    showToolTip: true
                    colorBg: 'transparent'
                    model: [
                        { value: 0, label: "无" },
                        { value: 1, label: "奇校验" },
                        { value: 2, label: "偶校验" },
                        { value: 3, label: "标记" },
                        { value: 4, label: "空格" }
                    ]
                    currentIndex: 0 // 无
                    onCurrentIndexChanged: serialController.parity = model[currentIndex].value
                    Layout.fillWidth: true
                }

                // 流控制
                Label { text: "流控制:"; Layout.alignment: Qt.AlignRight }
                HusSelect {
                    id: flowControlComboBox
                    editable: false
                    showToolTip: true
                    colorBg: 'transparent'
                    model: [
                        { value: 0, label: "无" },
                        { value: 1, label: "硬件" },
                        { value: 2, label: "软件" }
                    ]
                    currentIndex: 0 // 无
                    onCurrentIndexChanged: serialController.flowControl = model[currentIndex].value
                    Layout.fillWidth: true
                }
            }
            }
        }

        // 数据发送区域
        HusCard {
            title: "数据发送"
            width: parent.width
            Layout.fillWidth: true
            color: 'transparent'
            bodyDelegate:
                Item {
                height: 120
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10

                // 发送数据输入
                HusTextArea {
                    id: sendTextArea
                    placeholderText: "请输入要发送的数据..."
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 40
                    Layout.minimumWidth: 120
                    Layout.preferredHeight: 40
                    colorBg: 'transparent'
                }

                RowLayout {
                    Layout.fillWidth: true

                    HusCheckBox {
                        id: hexSendCheckBox
                        text: "十六进制发送"
                    }

                    HusCheckBox {
                        id: autoNewlineCheckBox
                        text: "自动换行"
                        checked: true
                    }

                    Item { Layout.fillWidth: true }

                    HusButton {
                        text: "清空"
                        type: HusButton.Type_Default
                        onClicked: sendTextArea.clear()
                    }

                    HusButton {
                        text: "发送"
                        type: HusButton.Type_Primary
                        enabled: serialController.isConnected
                        onClicked: {
                            var data = sendTextArea.text;
                            if (hexSendCheckBox.checked) {
                                // 处理十六进制发送
                                serialController.sendHexData(data);
                            } else {
                                serialController.sendData(data);
                            }
                            
                            if (autoNewlineCheckBox.checked) {
                                sendTextArea.text += "\n";
                            }
                        }
                    }
                }
            }
            }
        }

        // 数据接收区域
        HusCard {
            title: "数据接收"
            width: parent.width
            Layout.fillWidth: true
            color: 'transparent'
            bodyDelegate:
            Item {
                height: 200
            ColumnLayout {
                anchors.fill: parent
                anchors.margins: 10
                spacing: 10

                // 接收数据显示
                HusRectangle {
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 60
                    Layout.minimumWidth: 120
                    Layout.preferredHeight: 80
                    color: '#E6F7FF'
                    border.width: 0
                    topLeftRadius: 10
                    topRightRadius: 10
                    bottomLeftRadius: 10
                    bottomRightRadius: 10

                    Flickable {
                        id: receiveFlickable
                        anchors.fill: parent
                        anchors.margins: 5
                        contentWidth: width
                        contentHeight: receiveText.implicitHeight
                        clip: true

                        HusText {
                            id: receiveText
                            width: parent.width
                            text: serialController.receivedData
                            wrapMode: Text.Wrap
                            font.family: "Consolas, monospace"
                            font.pixelSize: 12

                            onImplicitHeightChanged: {
                                receiveFlickable.contentY = receiveText.implicitHeight - receiveFlickable.height
                            }
                        }

                        ScrollBar.vertical: HusScrollBar { }
                    }
                }

                RowLayout {
                    Layout.fillWidth: true

                    HusCheckBox {
                        id: hexDisplayCheckBox
                        text: "十六进制显示"
                    }

                    HusCheckBox {
                        id: autoScrollCheckBox
                        text: "自动滚动"
                        checked: true
                    }

                    HusCheckBox {
                        id: timestampCheckBox
                        text: "显示时间戳"
                    }

                    Item { Layout.fillWidth: true }

                    HusButton {
                        text: "清空接收"
                        type: HusButton.Type_Default
                        onClicked: serialController.clearReceivedData()
                    }

                    HusButton {
                        text: "保存数据"
                        type: HusButton.Type_Filled
                        enabled: serialController.receivedData.length > 0
                        onClicked: serialController.saveReceivedData()
                    }
                }
            }
            }
        }

        HusCard {
            id: serialInfoCard
            width: parent.width
            height:  320
            color: 'transparent'
            Layout.fillWidth: true
            titleDelegate: Item {
                height: 48

                Column {
                    width: parent.width
                    spacing: 10
                    padding: 10

                    Row {
                        spacing: 8
                        width: parent.width

                        HusIconText {
                            iconSource: RemixIcon.SpeedUpLine
                            font.family: "remixicon"
                            iconSize: 24
                        }

                        HusText {
                            text: "串口统计"
                            anchors.verticalCenter: parent.verticalCenter  // 垂直居中
                        }
                    }

                    HusDivider {
                        width: parent.width
                        height: 10
                    }
                }
            }
            bodyDelegate:
            Item {
                height: serialInfoCard.height - 48

                GridLayout {
                    anchors.fill: parent
                    anchors.margins: 15
                    columns: 2
                    columnSpacing: 15
                    rowSpacing: 15

                    // 第一个统计卡片
                    HusRectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 60
                        Layout.minimumWidth: 120
                        Layout.preferredHeight: 80
                        Layout.alignment: Qt.AlignLeft
                        color: '#E6F7FF'
                        border.width: 0
                        border.color: '#1890FF'
                        border.style: Qt.SolidLine
                        topLeftRadius: 10
                        topRightRadius: 10
                        bottomLeftRadius: 10
                        bottomRightRadius: 10

                        Item {
                            anchors.fill: parent
                            anchors.margins: 10

                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 10

                                HusAvatar {
                                    iconSource: HusIcon.ArrowUpOutlined
                                    colorBg: '#1890FF'
                                }

                                Column {
                                    spacing: 5
                                    Label {
                                        text: "发送字节数:"
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Label {
                                        text: serialController.sentBytes
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }

                    HusRectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 60
                        Layout.minimumWidth: 120
                        Layout.preferredHeight: 80
                        Layout.alignment: Qt.AlignLeft  // 居中对齐
                        color: '#F6FFED'
                        border.width: 0
                        border.color: '#52C41A'
                        border.style: Qt.SolidLine
                        topLeftRadius: 10
                        topRightRadius: 10
                        bottomLeftRadius: 10
                        bottomRightRadius: 10

                        Item {
                            anchors.fill: parent
                            anchors.margins: 10

                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 10

                                HusAvatar {
                                    iconSource: HusIcon.ArrowDownOutlined
                                    colorBg: '#52C41A'
                                }

                                Column {
                                    spacing: 5
                                    Label {
                                        text: "接收字节数:"
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Label {
                                        text: serialController.receivedBytes
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }

                    HusRectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 60
                        Layout.minimumWidth: 120
                        Layout.preferredHeight: 80
                        Layout.alignment: Qt.AlignLeft
                        color: '#FFF7E6'
                        border.width: 0
                        border.color: '#FA8C16'
                        border.style: Qt.SolidLine
                        topLeftRadius: 10
                        topRightRadius: 10
                        bottomLeftRadius: 10
                        bottomRightRadius: 10

                        Item {
                            anchors.fill: parent
                            anchors.margins: 10

                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 10

                                HusAvatar {
                                    iconSource: HusIcon.ArrowUpOutlined
                                    colorBg: '#FA8C16'
                                }

                                Column {
                                    spacing: 5
                                    Label {
                                        text: "发送速率:"
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Label {
                                        text: serialController.sendRate + " B/s"
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }

                    HusRectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 60
                        Layout.minimumWidth: 120
                        Layout.preferredHeight: 80
                        Layout.alignment: Qt.AlignLeft
                        color: '#E6FFFB'
                        border.width: 0
                        border.color: '#13C2C2'
                        border.style: Qt.SolidLine
                        topLeftRadius: 10
                        topRightRadius: 10
                        bottomLeftRadius: 10
                        bottomRightRadius: 10

                        Item {
                            anchors.fill: parent
                            anchors.margins: 10

                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 10

                                HusAvatar {
                                    iconSource: HusIcon.ArrowDownOutlined
                                    colorBg: '#13C2C2'
                                }

                                Column {
                                    spacing: 5
                                    Label {
                                        text: "接收速率:"
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Label {
                                        text: serialController.receiveRate + " B/s"
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }

                    HusRectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 60
                        Layout.minimumWidth: 120
                        Layout.preferredHeight: 80
                        Layout.alignment: Qt.AlignLeft
                        color: '#F9F0FF'
                        border.width: 0
                        border.color: '#722ED1'
                        border.style: Qt.SolidLine
                        topLeftRadius: 10
                        topRightRadius: 10
                        bottomLeftRadius: 10
                        bottomRightRadius: 10

                        Item {
                            anchors.fill: parent
                            anchors.margins: 10

                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 10

                                HusAvatar {
                                    iconSource: HusIcon.LinkOutlined
                                    colorBg: '#722ED1'
                                }

                                Column {
                                    spacing: 5
                                    Label {
                                        text: "连接时间:"
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Label {
                                        text: serialController.connectionTime
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }

                    HusRectangle {
                        Layout.fillWidth: true
                        Layout.fillHeight: true
                        Layout.minimumHeight: 60
                        Layout.minimumWidth: 120
                        Layout.preferredHeight: 80
                        Layout.alignment: Qt.AlignLeft
                        color: '#FFE5E3'
                        border.width: 0
                        border.color: '#FF4D4F'
                        border.style: Qt.SolidLine
                        topLeftRadius: 10
                        topRightRadius: 10
                        bottomLeftRadius: 10
                        bottomRightRadius: 10

                        Item {
                            anchors.fill: parent
                            anchors.margins: 10

                            Row {
                                anchors.verticalCenter: parent.verticalCenter
                                spacing: 10

                                HusAvatar {
                                    iconSource: HusIcon.ExclamationCircleOutlined
                                    colorBg: '#FF4D4F'
                                }

                                Column {
                                    spacing: 5
                                    Label {
                                        text: "错误计数:"
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                    Label {
                                        text: serialController.errorCount
                                        font.bold: true
                                        anchors.horizontalCenter: parent.horizontalCenter
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    Component.onCompleted: {
        console.log("QLinkSerialPage 页面加载完成");
        // 初始化串口控制器
        serialController.refreshPorts();
    }

    
}
