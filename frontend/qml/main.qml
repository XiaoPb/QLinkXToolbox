import QtQuick 2.15
import QtQuick.Controls 2.15
import QtQuick.Layouts 1.15
import HuskarUI.Basic
import GLinkXToolbox


HusWindow {
    id: rootApplicationWindow
    width: 1300
    height: 850
    opacity: 1
    minimumWidth: 800
    minimumHeight: 600
    title: qsTr('QLinkXToolbox')
    followThemeSwitch: true
    captionBar.visible: Qt.platform.os === 'windows' || Qt.platform.os === 'linux' || Qt.platform.os === 'osx'
    captionBar.height: captionBar.visible ? 30 : 0
    captionBar.color: HusTheme.Primary.colorFillTertiary
    captionBar.showThemeButton: true
    captionBar.showTopButton: true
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
    captionBar.themeCallback: () => {

    }
    captionBar.topCallback: (checked) => {
        HusApi.setWindowStaysOnTopHint(rootApplicationWindow, checked);
    }
    captionBar.winPresetButtonsDelegate: Row {
        Connections {
            target: captionBar
            function onWindowAgentChanged() {
                captionBar.addInteractionItem(themeButton);
                captionBar.addInteractionItem(topButton);
            }
        }

        HusCaptionButton {
            id: themeButton
            height: parent.height
            noDisabledState: true
            iconSource: HusTheme.isDark ? HusIcon.MoonOutlined : HusIcon.SunOutlined
            iconSize: 14
            contentDescription: qsTr('明暗主题切换')
            onClicked: captionBar.themeCallback();
        }

        HusCaptionButton {
            id: topButton
            height: parent.height
            noDisabledState: true
            iconSource: HusIcon.PushpinOutlined
            iconSize: 14
            checkable: true
            checked: captionBar.topButtonChecked
            contentDescription: qsTr('置顶')
            onClicked: captionBar.topCallback(checked);
        }
    }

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

    property var applicationGlobal: ApplicationGlobal{}
    Rectangle {
        id: applicationBackground
        anchors.fill: content
        color: '#f5f5f5'
        opacity: 0.2
    }


    Item {
        id: content
        anchors.top: rootApplicationWindow.captionBar.bottom
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.right: parent.right

        Rectangle {
            id: authorCard
            width: visible ? applicationMenu.defaultMenuWidth : 0
            height: visible ? 80 : 0
            anchors.top: parent.top
            anchors.topMargin: 5
            radius: HusTheme.Primary.radiusPrimary
            color: hovered ? HusTheme.isDark ? '#10ffffff' : '#10000000' : 'transparent'
            visible: applicationMenu.compactMode === HusMenu.Mode_Relaxed
            clip: true

            property bool hovered: authorCardHover.hovered



            Item {
                width: parent.width
                height: 36

                HusShadow {
                    anchors.fill: back
                    source: back
                    shadowOpacity: 0.1
                    shadowScale: 1.0
                    shadowVerticalOffset: 21.0
                    shadowHorizontalOffset: 15.0
                    paddingRect: Qt.rect(width * shadowScale, height * shadowScale, width * shadowScale, height * shadowScale)
                }

                HusRectangle {
                    id: back
                    width: 36
                    height: 36
                    anchors.centerIn: parent
                    color: '#8ad9efff'
                    topLeftRadius: 100
                    topRightRadius: 5
                    bottomLeftRadius: 5
                    bottomRightRadius: 100
                    visible: false
                }
            }

            HoverHandler {
                id: authorCardHover
            }
        }

        HusMenu {
            id: applicationMenu
            anchors.left: parent.left
            anchors.top: authorCard.bottom
            anchors.bottom: buttonsColumn.top
            // compactMode: applicationMenu.width < 100 ? HusMenu.Mode_Standard : HusMenu.Mode_Relaxed
            showEdge: true
            showToolTip: true
            defaultMenuWidth: 160
            defaultSelectedKey: ['HomePage']
            initModel: applicationGlobal.menus

            menuIconDelegate: HusIconText {
                color: menuButton.colorText
                iconSize: menuButton.iconSize
                iconSource: menuButton.iconSource
                verticalAlignment: Text.AlignVCenter
                font.family: "remixicon"

                property var model: parent.model
                property var menuButton: parent.menuButton
                property string tagState: model.state ?? ''
            }

            menuLabelDelegate: HusText {
                text: menuButton.text
                font: menuButton.font
                color: menuButton.colorText
                elide: Text.ElideRight

                property var model: parent.model
                property var menuButton: parent.menuButton
                property string tagState: model.state ?? ''

                HusTag {
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    text: parent.tagState
                    presetColor: parent.tagState === 'New' ? 'red' : 'green'
                    visible: parent.tagState !== ''
                }
            }

            menuBgDelegate: Rectangle {
                radius: menuButton.radiusBg.all
                color: menuButton.colorBg
                border.color: menuButton.colorBorder
                border.width: 1

                property var model: parent.model
                property var menuButton: parent.menuButton
                property string badgeState: model.badgeState ?? ''

                Behavior on color { enabled: applicationMenu.animationEnabled; ColorAnimation { duration: HusTheme.Primary.durationMid } }
                Behavior on border.color { enabled: applicationMenu.animationEnabled; ColorAnimation { duration: HusTheme.Primary.durationMid } }

                HusBadge {
                    anchors.left: undefined
                    anchors.right: parent.right
                    anchors.top: parent.top
                    anchors.bottom: undefined
                    anchors.margins: 1
                    dot: true
                    presetColor: parent.badgeState == 'New' ? 'red' : 'green'
                    visible: parent.badgeState !== ''
                }
            }

            onClickMenu: function(deep, key, keyPath, data) {
                if (data) {
                    if (data.hasOwnProperty('menuChildren')) {
                        setDataProperty(key, 'badgeState', '');
                    } else {
                        console.debug('onClickMenu', deep, key, keyPath, JSON.stringify(data));
                        // 设置页面属性
                        var targetLoader = container.pageLoaders[key];
                        if (targetLoader) {
                            targetLoader.version = data.addVersion || data.updateVersion || '';
                            targetLoader.desc = data.desc || '';
                            targetLoader.tagState = data.state || '';
                        }
                        // 切换到目标页面
                        container.switchPage(key);
                    }
                }
            }


        }

        Loader {
            id: aboutLoader
            active: false
            visible: false
            sourceComponent: QLinkAboutPage { visible: aboutLoader.visible }
        }

        Loader {
            id: settingsLoader
            active: false
            visible: false
            sourceComponent: QLinkSettingsPage {
                visible: settingsLoader.visible
            }
        }

        Column {
            id: buttonsColumn
            width: applicationMenu.width
            anchors.bottom: parent.bottom

            HusIconButton {
                id: aboutButton
                width: parent.width
                height: 40
                type: HusButton.Type_Text
                radiusBg.all: 0
                text: applicationMenu.compactMode !== HusMenu.Mode_Relaxed ? '' : qsTr('关于')
                colorText: HusTheme.Primary.colorTextBase
                iconSize: applicationMenu.defaultMenuIconSize
                iconSource: HusIcon.UserOutlined
                onClicked: {
                    if (!aboutLoader.active)
                        aboutLoader.active = true;
                    aboutLoader.visible = !aboutLoader.visible;
                }

                HusToolTip {
                    visible: parent.hovered
                    showArrow: true
                    text: qsTr('关于')
                }
            }

            HusIconButton {
                id: setttingsButton
                width: parent.width
                height: 40
                type: HusButton.Type_Text
                radiusBg.all: 0
                text: applicationMenu.compactMode !== HusMenu.Mode_Relaxed ? '' : qsTr('设置')
                colorText: HusTheme.Primary.colorTextBase
                iconSize: applicationMenu.defaultMenuIconSize
                iconSource: HusIcon.SettingOutlined
                onClicked: {
                    if (!settingsLoader.active)
                        settingsLoader.active = true;
                    settingsLoader.visible = !settingsLoader.visible;
                }

                HusToolTip {
                    visible: parent.hovered
                    showArrow: true
                    text: qsTr('设置')
                }
            }
        }

        Item {
            id: container
            anchors.left: applicationMenu.right
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            anchors.margins: 5
            clip: true

            property string currentPage: 'HomePage'
            property var pageLoaders: ({})
            property var pageSources: ({
                'HomePage': 'qrc:/GLinkXToolbox/qml/pages/QLinkHomePage.qml',
                'SerialPage': 'qrc:/GLinkXToolbox/qml/pages/QLinkSerialPage.qml',
                'BluetoothPage': 'qrc:/GLinkXToolbox/qml/pages/QLinkBluetoothPage.qml',
                'DashboardPage': 'qrc:/GLinkXToolbox/qml/pages/QLinkDashboardPage.qml',
                'DataPage': 'qrc:/GLinkXToolbox/qml/pages/QLinkDataPage.qml'
            })

            // 动态创建页面Loader
            function createPageLoader(pageKey) {
                if (container.pageLoaders[pageKey]) {
                    return container.pageLoaders[pageKey];
                }

                // 直接使用QtQuick的Loader组件
                var loader = Qt.createQmlObject(`
                    import QtQuick 2.15
                    Loader {
                        anchors.fill: parent
                        source: "${container.pageSources[pageKey]}"
                        active: false
                        property string tagState: ""
                        property string version: ""
                        property string desc: ""
                    }
                `, container, "pageLoader_" + pageKey);
                
                if (loader) {
                    // 绑定visible属性到currentPage
                    loader.visible = Qt.binding(function() {
                        return container.currentPage === pageKey;
                    });
                    
                    container.pageLoaders[pageKey] = loader;
                    return loader;
                } else {
                    console.error("Failed to create Loader for page:", pageKey);
                    return null;
                }
            }

            // 获取或创建页面Loader
            function getOrCreatePageLoader(pageKey) {
                var loader = container.pageLoaders[pageKey];
                if (!loader) {
                    loader = container.createPageLoader(pageKey);
                }
                return loader;
            }

            HusSwitchEffect {
                id: applicationSwitchEffect
                anchors.fill: parent
                duration: 200
                type: HusSwitchEffect.Type_Opacity
                maskScale: animationTime * 3
                maskRotation: (1.0 - animationTime) * 360

                property string targetPage: ''

                function switchToSource(pageKey) {
                    if (container.currentPage !== pageKey) {
                        // 设置目标页面
                        applicationSwitchEffect.targetPage = pageKey;
                        
                        // 获取或创建目标页面的Loader
                        var targetLoader = container.getOrCreatePageLoader(pageKey);
                        if (targetLoader && !targetLoader.active) {
                            targetLoader.active = true;
                        }
                        
                        // 获取当前页面的Loader
                        var currentLoader = container.getOrCreatePageLoader(container.currentPage);
                        
                        // 确保目标Loader可见性正确
                        targetLoader.visible = false;
                        
                        // 启动切换动画
                        applicationSwitchEffect.startSwitch(currentLoader, targetLoader);
                    }
                }

                onFinished: {
                    // 动画完成后更新当前页面
                    if (applicationSwitchEffect.targetPage) {
                        container.currentPage = applicationSwitchEffect.targetPage;
                        applicationSwitchEffect.targetPage = '';
                        var currentLoader = container.getOrCreatePageLoader(container.currentPage);
                        currentLoader.visible = true;
                    }
                }
            }

            // 初始化页面切换逻辑
            function switchPage(pageKey) {
                if (container.currentPage !== pageKey) {
                    applicationSwitchEffect.switchToSource(pageKey);
                }
            }

            // 初始化时创建首页Loader
            Component.onCompleted: {
                var homeLoader = container.getOrCreatePageLoader('HomePage');
                if (homeLoader) {
                    homeLoader.active = true;
                }
            }
        }
    }

}
