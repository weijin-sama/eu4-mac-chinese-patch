# 欧陆风云4 Mac 中文补丁（Mac 版双字节补丁）

> 本项目由 AI（Anthropic 的 Claude）编写。安装及使用出现问题请咨询你的 AI 助手，也欢迎提 Issue。

让 Mac 版《欧陆风云4》显示 52 汉化组汉化 mod 的中文，相当于 Windows 上的「双字节补丁」：

- 界面、提示框、按钮显示中文
- 地图上的国名、地名显示中文
- 可以用输入法打中文（国家改名、存档名、聊天等），全屏下也能看到输入法候选框

本补丁不含任何汉化文本，也不含任何游戏文件，只负责让游戏能显示和输入中文。

## 下载与安装

- **Steam 创意工坊**：<https://steamcommunity.com/sharedfiles/filedetails/?id=3852908354>
  订阅后在「终端」里运行：
  ```
  bash ~/Library/Application\ Support/Steam/steamapps/workshop/content/236850/3852908354/install.command
  ```
- **直接下载**：在本仓库的 Releases 里下载 zip，解压后双击「安装.command」。

安装后从 Steam 正常启动游戏，在 Paradox 启动器的播放集里启用汉化 mod（Chinese Language Mod for 1.37）即可。
卸载：运行 `uninstall.command`（或「卸载.command」），或在 Steam 里「验证游戏文件完整性」。

详细的使用说明和注意事项见 [installer/readme.txt](installer/readme.txt)。

## 适用范围

- Steam 版《欧陆风云4》1.37.5.0（Mac）
- 在 Apple 芯片的 Mac（Rosetta）上测试通过；Intel 芯片的 Mac 理论上可用，但没有实测
- GOG、Epic 等其他版本的程序不同，安装程序会识别出来并拒绝，不会改动游戏
- 全屏分辨率需和屏幕默认分辨率一致，输入法候选框才能显示

## 工作原理

**加载**：安装程序先用 SHA-256 确认游戏程序是原版 1.37.5.0，备份为 `eu4.orig-1.37.5.0`，再在 Mach-O 头部的空余位置加一条 `LC_LOAD_WEAK_DYLIB`（`@executable_path/../Frameworks/libeu4cn.dylib`），并把补丁放进 `eu4.app/Contents/Frameworks/`。游戏数据文件一个不改。

**运行时补丁**：dylib 的构造函数读取游戏自带的符号表，先逐字节核对全部 30 处要改的代码，任何一处对不上就什么都不改；全部吻合后，在每处写入 5 字节的 `jmp`/`call`，经近端跳板转到 `stubs.S` 里的汇编桩或 `eu4cn.c` 里的 C 函数。

**文字显示**
- 字体对象扩容到可容纳 U+0000–U+FFFF 的字形，`.fnt` 读取放宽字符编号上限，纹理大小上限放宽（地图字体约 49 MB）
- 解码 52 汉化 mod 的转义编码（`0x10`–`0x13` 加两字节），覆盖 RenderToScreen、RenderToTexture、各类宽高计算
- 地图名：`CString::ToUpper/ToLower` 跳过中文；`FillVertexBuffer`、`CurveText` 按整字取字形；字间距和沿曲线的排布规则参考 Windows 版 EU4dll 的 map_justify

**中文输入**
- `SDL_TEXTINPUT` 的 UTF-8 文本转换成 52 mod 的编码，逐字节送进游戏的输入事件
- 退格、Delete、左右方向键按整个汉字处理
- 输入法组字期间拦截退格、回车、Esc、方向键，避免误删、误发送
- 输入框获得焦点时设置输入法候选框的位置

**全屏与候选框**：游戏内置的 SDL 2.0.14 在独占全屏时总会独占显示器（`CGCaptureAllDisplays`），系统遮罩会挡住输入法候选框。补丁让「和桌面同样大小」的全屏改走桌面模式、不独占显示器；组字时再把游戏窗口从 `CGShieldingWindowLevel` 临时降到普通层级，候选框选完立刻恢复。

运行日志：`~/Documents/Paradox Interactive/Europa Universalis IV/logs/eu4cn.log`

## 编译

```
./build.sh
```

- macOS：需要 Xcode 命令行工具（`xcode-select --install`）；这条路径还没有实测过
- Linux：需要 clang 和 ld64.lld，用 `src/libSystem.tbd` 交叉链接（发布版就是这样编译的，结果可逐字节复现）

产物在 `build/libeu4cn.dylib`，替换 `installer/` 里的同名文件即可打包。

## 测试

```
./tests/run_tests.sh
```

需要 x86_64 Linux 和 gcc。测试把汇编桩改成 ELF 符号后，用假的游戏函数、假的 CString 和假的 Objective-C 调用驱动补丁代码，覆盖编码转换、字形查找、地图排布、文字输入、输入法组字、窗口层级和全屏模式替换。

## 目录

```
src/        补丁源码（eu4cn.c、stubs.S）和交叉链接用的 libSystem.tbd
installer/  安装、卸载脚本，common.sh（版本校验值、加载项数据），用户说明
tests/      单元测试
build.sh    编译脚本
```

## 致谢

- 52 汉化组：汉化 mod 及其中文编码方案
- [EU4dll](https://github.com/matanki-saito/EU4dll)（Windows 版双字节补丁，MIT 协议）：地图地名排布规则参考自该项目

## 声明

本项目为非官方作品，与 Paradox Interactive、52 汉化组均无关联。仓库中不包含任何游戏文件或汉化文本。以 MIT 协议发布，见 [LICENSE](LICENSE)。
