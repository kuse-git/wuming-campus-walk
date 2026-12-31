# 南师漫游 · 武鸣校区

**[下载 Windows x64 安装包（Setup.exe，61.6 MiB）](https://github.com/kuse-git/wuming-campus-walk/releases/download/v1.2.0/WumingCampusWalk-v1.2.0-Setup-x64.exe)**　·　[免安装版 ZIP](https://github.com/kuse-git/wuming-campus-walk/releases/download/v1.2.0/WumingCampusWalk-v1.2.0-Windows-x64.zip)　·　[版本说明与校验值](https://github.com/kuse-git/wuming-campus-walk/releases/tag/v1.2.0)

在南宁师范大学武鸣校区，从南门步行到图书馆，骑车穿过南师广场，或用飞行背包俯瞰兰桂溪。支持第一、第三人称切换，下载后可离线游玩。

[拆建工坊 · 35 秒实机演示](https://github.com/kuse-git/wuming-campus-walk/releases/download/v1.2.0/WumingCampusWalk-v1.2.0-Workshop-1080p60.mp4)　·　[校园漫游 · v1.1.0 演示](https://github.com/kuse-git/wuming-campus-walk/releases/download/v1.1.0/WumingCampusWalk-v1.1.0-Gameplay-1080p60.mp4)　·　[校园原图和游戏对照](https://github.com/kuse-git/wuming-campus-walk/releases/download/v1.1.0/WumingCampusWalk-v1.1.0-Campus-Comparison.html)　·　[完整开发包](https://github.com/kuse-git/wuming-campus-walk/releases/download/v1.2.0/WumingCampusWalk-v1.2.0-Source.zip)

![在南师广场驾驶履带挖掘机](game/data/gallery/digger.jpg)

## 下载与启动

1. 下载上方的安装包，双击 `WumingCampusWalk-v1.2.0-Setup-x64.exe`，按中文向导安装。安装包未做代码签名，Windows 可能显示「未知发布者」。
2. 在完成页可以直接启动游戏、创建桌面快捷方式。以后从开始菜单搜索「南师漫游」即可找到游戏和图文操作指南。
3. 选择「开始漫游」，按 `W` 走过南门，按 `H` 查看帮助。若移动键没有反应，请先把中文输入法切到英文输入。

需要 Windows x64 和支持 OpenGL 4.3 的显卡驱动。可在 Windows 设置的「应用」中卸载。安装版与免安装版共用 `%APPDATA%\NNNU\WumingWalk\progress.txt`，卸载会保留进度。

**使用免安装版时**，完整解压 ZIP 后双击 `南师漫游.exe`，保留同目录的 `SDL2.dll` 和 `data` 文件夹。图文指南是 `操作指南.html`。

## 1.2.0 新增拆建工坊

从书本主界面或室外漫游按 `N`，也可点主界面右上角的「拆建工坊」。进入工坊后，校园人流暂时关闭。7 个分区有 **89 组可拆模型**，有些连廊、附楼和主楼共用一组。道路、桥梁和绿化保留。

| 工具 | 操作 |
| --- | --- |
| `G` 履带挖掘机 | 室外平地叫车。W / S 前进和倒车，A / D 原地转向，空格刹车。移动鼠标控制转台，Q 回正。圆环变金后，按住左键连续挥铲，第一铲出现裂纹，第二铲拆除。V 切换驾驶室，E 下车。 |
| `Y` 火箭筒 | 准星变金后按左键发射。右键或再按 Y 收起。 |
| `U` C4 | 靠近模型按左键标记，同一组再点一次可撤下。最多同时标记 6 组，右键或 Q 一起触发。 |
| `Backspace` 复原全校 | 也可按 N 或 Esc 后点「一键复原全校」。飞行中的道具、标记、碎块一并清除，恢复所有模型及碰撞。 |

![工坊工具与一键复原按钮](game/data/gallery/workshop.jpg)

按 `Enter` 可以代替鼠标左键。地图上的红叉表示已拆除，金色圆点表示已标记。选择「复原并退出工坊」可继续普通漫游、收集和挑战。拆建状态不会写进存档。

## 试试这几条路线

![飞越校园中轴和图书馆](game/data/gallery/jet.jpg)

- **南门 → 南师广场 → 图书馆**　用鼠标环顾四周，在图书馆入口按 `E` 进入中庭，再前往阅览室。
- **桂园 → 兰桂桥 → 3 号实验教学楼**　按 `M` 再按 `Tab`，选择桂园或兰桂溪畔。索引收录 7 个分区的 108 个地点，可追踪或直接前往。
- **南师广场上空 → 校园夜景**　按 `F` 启动飞行背包，按空格升高，按 `L` 切换天色。按 `P` 隐藏界面，按 `F12` 截图。

| 移动与视角 | 按键 |
| --- | --- |
| 移动、奔跑、跳跃 | `WASD` 或方向键、`Shift`、空格 |
| 转动镜头、调整距离、切换人称 | 鼠标、滚轮、`V` |
| 叫车 | `1` 观光车、`2` 电动踏板车、`3` 山地自行车、`4` 敞篷跑车 |
| 电动车翘头 | 骑上踏板车后按 `W` 加速，按住 `Q` 抬起前轮。松开 `Q` 或按空格制动可落地 |
| 上下车、进出图书馆 | `E` |
| 飞行背包 | `F` 开关、空格上升、`Ctrl` 下降、`Shift` 加速 |
| 分区地图 | `M` → `Tab` → `1` 至 `7` 选区，方向键选点，`G` 追踪或 `Enter` 前往 |
| 动作菜单 | 步行状态按 `Z`，也可按 `5` 至 `0` 直接表演 |
| 挑战与返回 | `T` 打开挑战，`R` 复位，`Home` 返回南门 |

| 电动车翘头 | 广场合跳 |
| --- | --- |
| ![电动踏板车的前轮离地](game/data/gallery/wheelie.jpg) | ![同伴参与广场舞蹈](game/data/gallery/duo.jpg) |

`5` 广西科目三　`6` 得吃庆祝舞　`7` 招手问好　`8` 双手比心　`9` 机械舞　`0` 跃起欢呼

想和同伴合跳，请在设置中开启校园人流，选择两侧有空位的室外平地，再按 `6`。开始移动即可停止表演。

## 从源码编译

项目使用 C++17、SDL2 与 OpenGL 4.3。仓库已包含运行数据和 SDL2 开发文件。准备好 LLVM-MinGW 后，在仓库根目录的 PowerShell 运行以下命令。

```powershell
.\build.ps1 release
.\game\Campus.exe
```

[开发说明](开发说明.md) 包含工具链版本、从场景源文件重新生成校园、检查 108 个入口和录制回放的方法。

## 场景与素材

本项目为个人创作，非学校官方发布。校园按三维导览图重建，建筑高度、背面与绿化存在估算。室内漫游开放图书馆中庭和阅览室。模型仅用于游戏体验。

学校名称及标识归相应权利人所有。详见[素材说明](game/data/credits/Art.txt)与[第三方组件和字体许可](game/data/credits)。
