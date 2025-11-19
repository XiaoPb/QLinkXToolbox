import QtQuick 2.15

Item {
    id: chartRoot
    width: 600
    height: 400

    // 图表属性
    property var data: []
    property color lineColor: "#5B8FF9"
    property color areaColor: "#5B8FF9"
    property real areaOpacity: 0.1
    property real lineWidth: 2
    property bool smooth: true
    property string title: "折线图"
    property var xAxis: ({})
    property var yAxis: ({})
    property var meta: ({})

    // 边距
    property real paddingTop: 40
    property real paddingBottom: 40
    property real paddingLeft: 50
    property real paddingRight: 30

    // 内部计算属性
    readonly property real chartWidth: width - paddingLeft - paddingRight
    readonly property real chartHeight: height - paddingTop - paddingBottom
    readonly property real chartX: paddingLeft
    readonly property real chartY: paddingTop

    // 颜色配置 - Ant Design 风格
    property var colors: ["#5B8FF9", "#5AD8A6", "#5D7092", "#F6BD16", "#E8684A", "#6DC8EC", "#9270CA", "#FF9D4D", "#269A99", "#FF99C3"]

    onDataChanged: {
        canvas.requestPaint()
        gridCanvas.requestPaint()
    }
    Column{
        anchors.fill: parent
        Text {
            text: title
        }

        Item {
            Canvas {
                id: gridCanvas
                anchors.fill: parent
                z: 0

                onPaint: {
                    var ctx = getContext("2d")
                    ctx.clearRect(0, 0, width, height)
                    drawGrid(ctx)
                    drawAxes(ctx)
                    drawTitle(ctx)
                }
            }
            Canvas {
                id: canvas
                anchors.fill: parent
                z: 1

                onPaint: {
                    var ctx = getContext("2d")
                    drawData(ctx)
                }
            }
        }
    }

    // 绘制网格和坐标轴
    function drawGrid(ctx) {
        ctx.save()
        ctx.strokeStyle = "#F0F0F0"
        ctx.lineWidth = 1

        // 水平网格线
        var ySteps = 5
        for (var i = 0; i <= ySteps; i++) {
            var y = chartY + (chartHeight / ySteps) * i
            ctx.beginPath()
            ctx.moveTo(chartX, y)
            ctx.lineTo(chartX + chartWidth, y)
            ctx.stroke()

            // Y轴标签
            if (data.length > 0) {
                var maxVal = getMaxValue()
                var minVal = getMinValue()
                var value = maxVal - (maxVal - minVal) * (i / ySteps)
                ctx.fillStyle = "#666"
                ctx.font = "12px Arial"
                ctx.textAlign = "right"
                ctx.fillText(value.toFixed(1), chartX - 10, y + 4)
            }
        }

        // 垂直网格线（如果数据存在）
        if (data.length > 0) {
            var xSteps = Math.min(data.length - 1, 10)
            for (var j = 0; j <= xSteps; j++) {
                var index = Math.floor((data.length - 1) * (j / xSteps))
                var x = chartX + (chartWidth / xSteps) * j

                ctx.beginPath()
                ctx.moveTo(x, chartY)
                ctx.lineTo(x, chartY + chartHeight)
                ctx.stroke()

                // X轴标签
                var label = data[index].x || data[index].label || index.toString()
                ctx.fillStyle = "#666"
                ctx.font = "12px Arial"
                ctx.textAlign = "center"
                ctx.fillText(label, x, chartY + chartHeight + 20)
            }
        }

        ctx.restore()
    }

    // 绘制坐标轴
    function drawAxes(ctx) {
        ctx.save()
        ctx.strokeStyle = "#D9D9D9"
        ctx.lineWidth = 1

        // X轴
        ctx.beginPath()
        ctx.moveTo(chartX, chartY + chartHeight)
        ctx.lineTo(chartX + chartWidth, chartY + chartHeight)
        ctx.stroke()

        // Y轴
        ctx.beginPath()
        ctx.moveTo(chartX, chartY)
        ctx.lineTo(chartX, chartY + chartHeight)
        ctx.stroke()

        ctx.restore()
    }

    // 绘制标题
    function drawTitle(ctx) {
        ctx.save()
        ctx.fillStyle = "#000"
        ctx.font = "bold 16px Arial"
        ctx.textAlign = "center"
        ctx.fillText(title, width / 2, 20)
        ctx.restore()
    }

    // 绘制数据
    function drawData(ctx) {
        if (data.length === 0) return

        ctx.save()

        // 绘制区域填充
        drawArea(ctx)

        // 绘制折线
        drawLine(ctx)

        // 绘制数据点
        drawPoints(ctx)

        ctx.restore()
    }

    // 绘制区域填充
    function drawArea(ctx) {
        if (data.length < 2) return

        var points = getDataPoints()
        var maxVal = getMaxValue()
        var minVal = getMinValue()
        var valueRange = maxVal - minVal

        ctx.fillStyle = areaColor
        ctx.globalAlpha = areaOpacity
        ctx.beginPath()

        // 移动到左下角
        ctx.moveTo(points[0].x, chartY + chartHeight)

        // 绘制数据线
        for (var i = 0; i < points.length; i++) {
            if (smooth && i > 0) {
                var prev = points[i-1]
                var curr = points[i]
                var cp1x = (prev.x + curr.x) / 2
                var cp2x = cp1x
                ctx.bezierCurveTo(cp1x, prev.y, cp2x, curr.y, curr.x, curr.y)
            } else {
                ctx.lineTo(points[i].x, points[i].y)
            }
        }

        // 移动到右下角并闭合路径
        ctx.lineTo(points[points.length-1].x, chartY + chartHeight)
        ctx.closePath()
        ctx.fill()

        ctx.globalAlpha = 1.0
    }

    // 绘制折线
    function drawLine(ctx) {
        if (data.length < 2) return

        var points = getDataPoints()

        ctx.strokeStyle = lineColor
        ctx.lineWidth = lineWidth
        ctx.lineJoin = "round"
        ctx.lineCap = "round"
        ctx.beginPath()

        ctx.moveTo(points[0].x, points[0].y)

        for (var i = 1; i < points.length; i++) {
            if (smooth) {
                var prev = points[i-1]
                var curr = points[i]
                var cp1x = (prev.x + curr.x) / 2
                var cp2x = cp1x
                ctx.bezierCurveTo(cp1x, prev.y, cp2x, curr.y, curr.x, curr.y)
            } else {
                ctx.lineTo(points[i].x, points[i].y)
            }
        }

        ctx.stroke()
    }

    // 绘制数据点
    function drawPoints(ctx) {
        var points = getDataPoints()

        for (var i = 0; i < points.length; i++) {
            ctx.fillStyle = lineColor
            ctx.strokeStyle = "#fff"
            ctx.lineWidth = 2

            ctx.beginPath()
            ctx.arc(points[i].x, points[i].y, 4, 0, Math.PI * 2)
            ctx.fill()
            ctx.stroke()
        }
    }

    // 获取数据点的屏幕坐标
    function getDataPoints() {
        var points = []
        var maxVal = getMaxValue()
        var minVal = getMinValue()
        var valueRange = maxVal - minVal

        for (var i = 0; i < data.length; i++) {
            var x = chartX + (chartWidth / (data.length - 1)) * i
            var normalizedY = (data[i].y - minVal) / valueRange
            var y = chartY + chartHeight - (normalizedY * chartHeight)
            points.push({x: x, y: y})
        }

        return points
    }

    // 获取最大值
    function getMaxValue() {
        if (data.length === 0) return 100
        return Math.max.apply(null, data.map(item => item.y))
    }

    // 获取最小值
    function getMinValue() {
        if (data.length === 0) return 0
        var minVal = Math.min.apply(null, data.map(item => item.y))
        return minVal > 0 ? 0 : minVal // 确保包含0
    }

    // 公共方法：更新数据
    function updateData(newData) {
        data = newData
        canvas.requestPaint()
        gridCanvas.requestPaint()
    }
}
