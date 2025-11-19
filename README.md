# QLinkXToolbox - 串口蓝牙通信应用

## 📋 项目概述

QLinkXToolbox 是一个基于 QT6 框架开发的前后端分离的串口和蓝牙通信应用程序。该项目采用现代化的软件架构设计，支持多种通信协议和设备连接方式。

## 🎯 核心特性

### 🔌 多协议通信支持
- **串口通信**：完整的串口设备管理和数据收发
- **蓝牙通信**：蓝牙设备扫描、连接和数据传输
- **协议扩展**：支持自定义通信协议插件化接入

### 📊 实时数据处理
- **数据流水线**：异步多线程数据处理
- **实时图表**：动态数据可视化和监控
- **数据存储**：历史数据记录和查询

### 🎨 现代化界面
- **QML 前端**：声明式UI开发，响应式设计
- **主题系统**：支持明暗主题切换
- **组件化**：可复用的UI组件库
- **UI框架**：「 [HuskarUI](https://github.com/mengps/HuskarUI) 」Ant-d 风格的 Qt Qml UI 套件

## 🏗️ 系统架构

### 前后端分离架构
```
┌─────────────────┐    ┌──────────────────┐    ┌─────────────────┐
│   QML 前端       │◄──►│   服务代理层      │◄──►│   后端核心      │
│   (GUI线程)      │    │   (桥接层)        │    │   (工作线程)    │
└─────────────────┘    └──────────────────┘    └─────────────────┘
```

### 模块化设计
- **后端核心**：设备通信、数据处理、业务逻辑
- **前端界面**：用户交互、数据展示、状态管理
- **共享组件**：通用类型、常量、配置管理

## 📁 项目结构

```
QLinkXToolbox/
├── 📱 前端模块 (frontend/)
│   ├── qml/                          # QML界面文件
│   │   ├── components/               # 可复用UI组件
│   │   ├── pages/                    # 应用页面
│   │   ├── models/                   # QML数据模型
│   │   └── themes/                   # 界面主题
│   └── cpp/                          # 前端C++代码
│       ├── bridge/                   # 前后端桥接
│       ├── models/                   # 数据模型
│       └── controllers/              # 界面控制器
├── ⚙️ 后端模块 (backend/)
│   ├── core/                         # 核心基础
│   │   ├── types/                    # 数据类型
│   │   ├── interfaces/               # 抽象接口
│   │   └── utils/                    # 工具类
│   ├── communication/                # 通信模块
│   │   ├── interfaces/               # 通信接口
│   │   ├── implementations/          # 具体实现
│   │   └── registry/                 # 注册机制
│   ├── data/                         # 数据处理
│   │   ├── pipeline/                 # 数据流水线
│   │   ├── processors/               # 数据处理器
│   │   ├── models/                   # 数据模型
│   │   └── storage/                  # 数据存储
│   └── services/                     # 业务服务
├── 🔗 共享模块 (shared/)
│   ├── types/                        # 共享类型
│   ├── constants/                    # 常量定义
│   └── config/                       # 配置管理
├── 🎨 资源文件 (resources/)
│   ├── images/                       # 图片资源
│   ├── fonts/                        # 字体文件
│   ├── styles/                       # 样式文件
│   └── translations/                 # 国际化文件
├── 🧪 测试代码 (tests/)
│   ├── backend/                      # 后端测试
│   ├── frontend/                     # 前端测试
│   └── shared/                       # 共享测试工具
└── 📦 应用配置 (app/)
    └── QLinkApplication.cpp          # 应用入口和配置
```

## 🚀 快速开始

### 系统要求
- **操作系统**: Windows 10/11, Linux, macOS
- **开发环境**: QT 6.5+
- **编译器**: MSVC, GCC, Clang
- **构建工具**: CMake 3.16+

### 构建步骤

1. **克隆项目**
   ```bash
   git clone https://github.com/XiaoPb/QLinkXToolbox.git
   cd QLinkXToolbox
   ```

2. **配置项目**
   ```bash
   mkdir build && cd build
   cmake .. -DCMAKE_PREFIX_PATH=/path/to/qt6
   ```

3. **编译项目**
   ```bash
   cmake --build . --config Release
   ```

4. **运行应用**
   ```bash
   ./QLinkXToolbox
   ```

### 开发环境设置

**推荐开发工具：**
- QT Creator 14.0+
- Visual Studio 2019+ with QT VS Tools
- CLion with CMake support

## 📖 使用指南

### 基本功能

1. **设备连接**
   - 扫描可用串口设备
   - 搜索蓝牙设备
   - 建立稳定连接

2. **数据通信**
   - 实时数据收发
   - 多协议支持
   - 数据格式转换

3. **数据可视化**
   - 实时曲线图表
   - 数据表格展示
   - 历史数据回放

### 高级功能

1. **协议扩展**
   ```cpp
   // 实现新的通信协议
   class CustomProtocol : public QLinkProtocolsInterface {
       // 实现协议接口
   };
   ```

2. **数据处理**
   - 自定义数据处理器
   - 数据过滤和转换
   - 批量数据处理

## 🔧 配置说明

### 应用配置
```yaml
application:
  name: GH_Protocol_App
  version: 1.0.0
  description: GH Protocol App
  debug: true
  log_level: debug

common:
  data_path: C:/Users/lenovo/GH_Protocol_App/data
  mode: serial
  auto_reconnect: true
serial:
  baud_rate: 400000
  data_bits: 8
  parity: none
  stop_bits: 1
  flow_control: none
  serial_port: ""
ble:
  ble_rx_uuid: 00000003-0000-1000-8000-00805F9B34FB
  ble_tx_uuid: 00000004-0000-1000-8000-00805F9B34FB
  device_name: CardiffB
  device_mac: FF:FF:FF:FF:FF:FF

```

### 构建配置
```cmake
# 启用特定功能
set(QLINK_ENABLE_SERIAL ON)
set(QLINK_ENABLE_BLUETOOTH ON)
set(QLINK_ENABLE_CHARTS ON)

# 配置安装路径
set(CMAKE_INSTALL_PREFIX /usr/local)
```

## 🧪 测试

### 运行测试套件
```bash
cd build
ctest --output-on-failure
```

### 测试覆盖范围
- **单元测试**: 核心算法和工具类
- **集成测试**: 模块间协作
- **界面测试**: 用户交互流程

## 📊 性能指标

### 通信性能
- **串口通信**: 最高 400000 bps
- **蓝牙通信**: 标准蓝牙速率
- **数据处理**: 支持 1000+ 数据点/秒

### 内存使用
- **基础内存**: ~50 MB
- **数据处理**: 动态内存管理
- **资源占用**: 优化的资源加载

## 🔄 扩展开发

### 添加新的通信协议

1. **实现协议接口**
   ```cpp
   class NewProtocol : public QLinkProtocolsInterface {
   public:
       QString getProtocolName() const override;
       QByteArray encodeData(const QVariantMap& data) const override;
       QVariantMap decodeData(const QByteArray& rawData) const override;
   };
   ```

2. **注册协议**
   ```cpp
   CommunicationRegistry::instance().registerProtocol<NewProtocol>();
   ```

### 自定义数据处理

1. **创建数据处理器**
   ```cpp
   class CustomProcessor : public QObject {
   Q_OBJECT
   public slots:
       void processData(const QByteArray& data);
   };
   ```

2. **集成到数据流水线**
   ```cpp
   dataPipeline->registerProcessor("custom", new CustomProcessor());
   ```

## 🐛 故障排除

### 常见问题

1. **设备连接失败**
   - 检查设备权限
   - 验证端口配置
   - 查看系统日志

2. **数据接收异常**
   - 检查波特率设置
   - 验证数据格式
   - 查看协议配置

3. **界面显示问题**
   - 检查QML组件加载
   - 验证资源文件路径
   - 查看主题配置

### 调试模式
启用调试日志：
```cpp
QLinkLogger::setLogLevel(QLinkLogger::Debug);
```

## 🤝 贡献指南

我们欢迎社区贡献！请阅读：
- [贡献指南](CONTRIBUTING.md)
- [代码规范](CODESTYLE.md)
- [提交说明](COMMIT_CONVENTION.md)

## 📄 许可证

本项目采用 MIT 许可证 - 查看 [LICENSE](LICENSE) 文件了解详情。

## 📞 支持与联系

- **项目主页**: [GitHub Repository](https://github.com/your-org/QLinkXToolbox)
- **问题反馈**: [Issue Tracker](https://github.com/your-org/QLinkXToolbox/issues)
- **文档网站**: [Documentation](https://qlink-docs.example.com)

## 🗺️ 开发路线图

### 近期计划
- [ ] 支持更多串口协议
- [ ] 增强蓝牙设备兼容性
- [ ] 优化数据可视化性能

### 长期规划
- [ ] Web端远程监控
- [ ] 移动端应用
- [ ] 云端数据同步

---

*QLinkXToolbox - 让设备通信更简单* 🔗