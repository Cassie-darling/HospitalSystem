# 医院诊疗信息管理系统（实验3）

Qt SQL 数据库模块与 View-Model 结构实验项目：一个基于 Qt Widgets + SQLite 的医院诊疗系统用户信息管理应用。

- 开发者：许龙奇
- 学号：2024414290337
- 班级：24软件3班
- 邮箱：19310924542@163.com
- 课程：Qt 应用程序开发（2026 年秋季）

## 功能特性

- 用户登录与注册：区分“用户名不存在”和“密码错误”，登录成功写入操作记录。
- 患者信息管理：列表显示、按姓名/身份证/手机号查询、新增、修改、删除（删除前确认）。
- 医生信息管理：列表显示、按姓名/工号查询、新增、修改、删除，科室名称通过关联模型显示。
- 科室信息管理：新增、修改、删除；被医生引用的科室禁止删除。
- 操作记录：记录登录、退出及患者/医生/科室的增删改操作，支持按关键字查询。
- 界面导航：QStackedWidget 多页面切换，代码方式创建工具栏、动作和用户信息控件。
- 状态反馈：查询结果数量、查询无结果提示、数据库连接失败提示、保存失败提示。
- 界面固定显示开发者姓名、学号与班级信息。

## 技术要点

| 内容 | 实现 |
| --- | --- |
| 数据库连接 | `QSqlDatabase`（QSQLITE 驱动），单例 `DatabaseManager` |
| 患者列表 | `QSqlTableModel` 子类 `PatientModel` |
| 医生列表 | `QSqlRelationalTableModel` 子类 `DoctorModel`，关联 Department 表 |
| 操作记录 | `QSqlQueryModel` 子类 `HistoryModel`，多表连接查询 |
| 自定义代理 | `SexDelegate`：性别列下拉框编辑，显示“男/女” |
| 页面切换 | `QStackedWidget` + QAction 工具栏导航 |
| 通用查询 | `QSqlQuery` 预处理语句完成增删改及条件查询 |

## 项目结构

```
HospitalSystem/
├─ HospitalSystem.pro          # qmake 工程文件
├─ main.cpp                    # 程序入口、数据库连接与初始化
├─ mainwindow.h/.cpp           # 主窗口、工具栏、QStackedWidget 导航
├─ database/
│  ├─ databasemanager.h/.cpp   # 单例数据库管理器（连接/建表/种子数据/日志）
│  ├─ schema.sql               # 数据库表结构（可在 Navicat 中执行）
│  └─ seed.sql                 # 初始示例数据
├─ models/
│  ├─ patientmodel.h/.cpp      # 患者 QSqlTableModel
│  ├─ doctormodel.h/.cpp       # 医生 QSqlRelationalTableModel
│  ├─ departmentmodel.h/.cpp   # 科室 QSqlTableModel
│  └─ historymodel.h/.cpp      # 操作记录 QSqlQueryModel
├─ delegates/
│  └─ sexdelegate.h/.cpp       # 性别列自定义代理
├─ dialogs/
│  ├─ patientdialog.h/.cpp     # 患者新增/修改对话框
│  ├─ doctordialog.h/.cpp      # 医生新增/修改对话框
│  ├─ departmentdialog.h/.cpp  # 科室新增/修改对话框
│  └─ registerdialog.h/.cpp    # 用户注册对话框
├─ widgets/
│  ├─ loginwidget.h/.cpp       # 登录页
│  ├─ welcomewidget.h/.cpp     # 欢迎页与功能入口
│  ├─ patientwidget.h/.cpp     # 患者管理页
│  ├─ doctorwidget.h/.cpp      # 医生管理页
│  ├─ departmentwidget.h/.cpp  # 科室管理页
│  └─ historywidget.h/.cpp     # 操作记录页
└─ .gitignore
```

## 数据库设计

数据库文件在程序首次运行时自动创建于可执行文件同级 `data/hospital.db`。

| 数据表 | 字段 |
| --- | --- |
| Department | ID（主键）、NAME |
| Doctor | ID（主键）、EMPLOYEE_NO（唯一）、NAME、DEPARTMENT_ID（外键） |
| Patient | ID（主键）、ID_CARD（唯一）、NAME、SEX、DOB、HEIGHT、WEIGHT、MOBILEPHONE、AGE、CREATEDTIMESTAMP |
| User | ID（主键）、FULLNAME、USERNAME（唯一）、PASSWORD |
| History | ID（自增主键）、USER_ID（外键）、EVENT、TIMESTAMP |

建表与示例数据脚本见 `database/schema.sql`、`database/seed.sql`，可在 Navicat Premium Lite 中直接运行。

## 构建与运行

环境：Qt 6.11.2（MinGW 13.1.0 64-bit）、qmake、mingw32-make、C++17。

```powershell
qmake HospitalSystem.pro
mingw32-make -j4
windeployqt --release --no-translations release\HospitalSystem.exe
.\release\HospitalSystem.exe
```

也可直接用 Qt Creator 打开 `HospitalSystem.pro` 构建运行。

## 默认账号

| 用户名 | 密码 | 姓名 |
| --- | --- | --- |
| admin | 123456 | 系统管理员 |
| doctor | 123456 | 门诊医生 |

## 异常与边界场景

- 数据库路径不可用：启动时弹出“数据库连接失败”并显示具体错误，程序退出。
- 错误用户名 / 错误密码：分别提示“用户名不存在”和“密码错误”。
- 查询无结果：表格为空，状态栏文字变红提示“未找到符合条件的患者记录”。
- 身份证号格式错误或重复：保存时拦截并提示，不写入数据库。
- 删除患者：弹出确认框，选择“否”不执行删除。
- 删除被医生引用的科室：提示仍有医生，禁止删除。
- 连续增删改查：每次操作后重新查询模型，界面与数据库保持一致。

## 实验报告

- [实验3 实验报告（docx）](docs/实验3-医院诊疗信息管理系统-实验报告-最终版.docx)
- Navicat 数据库设计截图：[表结构](docs/screenshots/navicat_tables.png)、[Patient 表数据](docs/screenshots/navicat_patient_data.png)

