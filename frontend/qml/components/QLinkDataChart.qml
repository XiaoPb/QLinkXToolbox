import QtQuick
import QtQuick.Controls
import GLinkXToolbox 1.0
import HuskarUI.Basic

Page {
    id: mainPage
    title: "QML 折线图示例"
    padding: 10
    Column {
        anchors.fill: parent
        AntLineChart {
            id: lineChart
            width: 700
            height: 400
            title: "月度销售额趋势"

            data: [
                { x: "1月", y: 120 },
                { x: "2月", y: 200 },
                { x: "3月", y: 150 },
                { x: "4月", y: 80 },
                { x: "5月", y: 170 },
                { x: "6月", y: 130 },
                { x: "7月", y: 220 },
                { x: "8月", y: 180 },
                { x: "9月", y: 250 },
                { x: "10月", y: 190 },
                { x: "11月", y: 280 },
                { x: "12月", y: 240 }
            ]

            lineColor: "#5B8FF9"
            areaColor: "#5B5F09"
            areaOpacity: 0.1
            lineWidth: 2
            smooth: true
        }

        // 添加一些控制按钮来演示交互
        Row {
            spacing: 10

            HusButton {
                text: "更新数据"
                onClicked: {
                    var newData = []
                    for (var i = 0; i < 12; i++) {
                        newData.push({
                            x: (i+1) + "月",
                            y: Math.random() * 300
                        })
                    }
                    lineChart.updateData(newData)
                }
            }

            HusButton {
                text: "切换颜色"
                onClicked: {
                    var colors = ["#5B8FF9", "#5AD8A6", "#E8684A", "#F6BD16"]
                    lineChart.lineColor = colors[Math.floor(Math.random() * colors.length)]
                    lineChart.areaColor = lineChart.lineColor
                }
            }
        }
    }
}
