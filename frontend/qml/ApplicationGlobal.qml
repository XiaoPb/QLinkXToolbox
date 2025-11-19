import QtQuick
import HuskarUI.Basic
import GLinkXToolbox

QtObject {
    id: root
    property int themeIndex: 8
    property var primaryTokens: []
    property var componentTokens: new Object
    property var menus: []
    property var options: []
    property var updates: []
    property var menuModel: [
        {
            key: 'HomePage',
            label: qsTr('首页'),
            iconSource: RemixIcon.Home3Line,
            source: 'qrc:/GLinkXToolbox/qml/pages/QLinkHomePage.qml'
        },
        {
            type: 'divider'
        },
        {
            key: 'SerialPage',
            label: qsTr('串口'),
            iconSource: RemixIcon.LinksLine,
            source: 'qrc:/GLinkXToolbox/qml/pages/QLinkSerialPage.qml'
        },
        {
            key: 'BluetoothPage',
            label: qsTr('蓝牙'),
            iconSource: RemixIcon.BluetoothLine,
            source: 'qrc:/GLinkXToolbox/qml/pages/QLinkBluetoothPage.qml'
        },
        {
            key: 'DashboardPage',
            label: qsTr('仪表盘'),
            iconSource: RemixIcon.DashboardLine,
            source: 'qrc:/GLinkXToolbox/qml/pages/QLinkDashboardPage.qml'
        },
        {
            key: 'DataPage',
            label: qsTr('数据'),
            iconSource: RemixIcon.NumbersLine,
            source: 'qrc:/GLinkXToolbox/qml/pages/QLinkDataPage.qml'
        }
    ]

        Component.onCompleted: {
        /*! 解析 Primary.tokens */
        for (const token in HusTheme.Primary) {
            primaryTokens.push({ label: `@${token}` });
        }
        /*! 解析 Component.tokens */
        const indexFile = `:/HuskarUI/theme/Index.json`;
        const indexObject = JSON.parse(HusApi.readFileToString(indexFile));
        for (const source in indexObject.__component__) {
            const __style__ = {};
            const parseImport = (name) => {
                const path = `:/HuskarUI/theme/${name}.json`;
                const fileContent = HusApi.readFileToString(path);
                if (!fileContent) {
                    console.warn("Failed to read file:", path);
                    return;
                }
                const object = JSON.parse(fileContent);
                const imports = object?.__init__?.__import__;
                const style = object.__style__;
                if (imports) {
                    imports.forEach(i => parseImport(i));
                }
                for (const token in style) {
                    __style__[token] = style[token];
                }
            }
            parseImport(source);

            const list = [];
            for (const token in __style__) {
                list.push({
                              'tokenName': token,
                              'tokenValue': {
                                  'token': token,
                                  'value': __style__[token],
                                  'rawValue': __style__[token],
                              },
                              'tokenCalcValue': token,
                          });
            }
            componentTokens[source] = list;
        }

        /*! 创建菜单等 */
        let __menus = [], __options = [], __updates = [];
        for (const item of menuModel) {
            if (item && item.menuChildren) {
                let hasNew = false;
                let hasUpdate = false;
                item.menuChildren.sort((a, b) => a.key.localeCompare(b.key));
                item.menuChildren.forEach(
                            object => {
                                object.state = object.addVersion ? 'New' : object.updateVersion ? 'Update' : '';
                                if (object.state) {
                                    if (object.state === 'New') hasNew = true;
                                    if (object.state === 'Update') hasUpdate = true;
                                }
                                if (object.label) {
                                    __options.push({
                                                       'key': object.key,
                                                       'value': object.key,
                                                       'label': object.label,
                                                       'state': object.state,
                                                   });
                                    __updates.push({
                                                       'name': object.key,
                                                       'desc': object.desc ?? '',
                                                       'tagState': object.state,
                                                       'version': object.addVersion || object.updateVersion || '',
                                                   });
                                }
                            });
                if (hasNew)
                    item.badgeState = 'New';
                else
                    item.badgeState = hasUpdate ? 'Update' : '';
            }
            __menus.push(item);
        }
        menus = __menus;
        options = __options.sort((a, b) => a.key.localeCompare(b.key));
        updates = __updates.sort(
                    (a, b) => {
                        const parts1 = a.version.split('.').map(Number);
                        const parts2 = b.version.split('.').map(Number);
                        for (let i = 0; i < Math.max(parts1.length, parts2.length); i++) {
                            const num1 = parts1[i] || 0;
                            const num2 = parts2[i] || 0;

                            if (num1 > num2) return -1;
                            if (num1 < num2) return 1;
                        }
                        return 0;
                    });
    }
}
