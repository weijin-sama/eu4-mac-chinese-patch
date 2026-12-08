欧陆风云4 Mac 中文补丁（Mac版双字节补丁）v1.4
=============================================

本 mod 由 AI 制作，安装及使用出现问题请咨询你的 AI 助手。

作用：让 Mac 版《欧陆风云4》显示 52 汉化组汉化 mod 的中文，相当于 Windows 上的「双字节补丁」。
界面、提示框、按钮和地图上的国名、地名都能显示中文，也能用输入法打中文（给国家改名、存档名、聊天等）。
本 mod 不含任何汉化文本，也不含任何游戏原文件，只负责让游戏能显示和输入中文。

适用范围
· Steam 版《欧陆风云4》1.37.5.0（Mac）
· 在 Apple 芯片的 Mac 上测试通过；Intel 芯片的 Mac 理论上可用，但没有实测
· GOG、Epic 等其他版本不适用（安装程序会识别出来并拒绝，不会改动游戏）
· 需要另外订阅汉化 mod：Chinese Language Mod for 1.37
· 可选：Chinese Language Supplementary Mod for 1.37（翻译动态地名、人名等）

安装（订阅后做一次即可；从旧版升级也一样）
1. 订阅本 mod，等 Steam 下载完成，然后退出游戏。
2. 打开「终端」（启动台 → 其他 → 终端，或用聚焦搜索「终端」）。
3. 把下面这一行复制进终端，回车：
   bash ~/Library/Application\ Support/Steam/steamapps/workshop/content/236850/3852908354/install.command
4. 看到「安装完成」后，以后直接从 Steam 正常启动游戏即可。
5. 在 Paradox 启动器的播放集里启用汉化 mod。本 mod 自身不需要启用（启用了也没有影响）。

如果游戏装在其他磁盘的 Steam 库里：把上面路径里的「~/Library/Application Support/Steam」
换成那个库的位置，并在命令末尾加上游戏文件夹路径，例如：
   bash "/Volumes/盘名/SteamLibrary/steamapps/workshop/content/236850/3852908354/install.command" "/Volumes/盘名/SteamLibrary/steamapps/common/Europa Universalis IV"

卸载
在终端运行同一文件夹里的 uninstall.command（把上面命令里的 install 换成 uninstall），
或者在 Steam 里对游戏「验证游戏文件完整性」。

安装做了什么
· 在游戏程序里加了一条「启动时加载补丁」的记录（原版程序会备份为 eu4.orig-1.37.5.0）
· 把补丁文件 libeu4cn.dylib 放进 eu4.app/Contents/Frameworks/
· 补丁只在游戏运行时改内存里的代码，不改任何游戏数据文件
· 补丁启动时会先逐字节核对要改的位置，对不上就什么都不改，游戏照常运行

打中文
· 用系统自带的拼音输入法（或其他中文输入法）直接在游戏的输入框里打字即可，候选框里可以用数字键或鼠标选词。
· 拼音还没选字时，退格、回车、Esc、方向键只作用于输入法，不会删掉输入框里的字，也不会误发送或关掉窗口。
· 全屏模式下，补丁会在打拼音时把游戏窗口临时降一层，让候选框露出来；选完字马上恢复。
  这期间 Mac 的菜单栏或程序坞可能会短暂出现，属正常现象。

注意事项
· 全屏分辨率要和屏幕默认分辨率一致（例如 13 寸 MacBook Air 是 1470×956），候选框才能显示。
  设成其他全屏分辨率时游戏会独占屏幕，候选框会被挡住。
· 窗口模式下不要选比屏幕还大的分辨率，否则窗口下半截会跑到屏幕外，点不到按钮。
  万一发生了：按 ⌘Q 退出游戏，打开 文稿/Paradox Interactive/Europa Universalis IV/ 里的
  pdx_settings.txt，把 display_mode 改成 "fullscreen"，两个 resolution 改成屏幕分辨率，保存后再启动。
· 游戏更新、或者用 Steam「验证游戏文件完整性」之后，补丁会被移除，重新运行一次安装命令即可。
  游戏升级到新版本后，安装程序会提示版本不对，需要等补丁适配。
· 地图上仍是英文的地名，多半是「动态地名」，订阅上面说的 Supplementary Mod 即可。
· 补丁运行日志：文稿/Paradox Interactive/Europa Universalis IV/logs/eu4cn.log

已知不足
· 输入法候选框的位置是按输入框位置估算的，个别界面可能会偏一点。
· 用鼠标在中文中间点击定位光标时，偶尔会落在一个字的中间；按一两下左右方向键就能对齐。
· 特别小的省份配上大字时，地名可能略挤（Windows 版补丁也是这样）。

致谢
· 52 汉化组：汉化 mod 及其中文编码方案
· EU4dll（Windows 版双字节补丁，MIT 协议）：地图地名排布规则参考自该项目

本补丁为非官方作品，与 Paradox Interactive、52 汉化组均无关联。
