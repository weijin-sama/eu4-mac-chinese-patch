#!/bin/bash
# EU4（Mac 版 1.37.5.0）中文补丁 —— 安装
# 用法：双击运行；游戏不在 Steam 默认位置时，在终端里运行并把游戏文件夹作为参数：
#   bash install.command "/路径/Europa Universalis IV"
cd "$(dirname "$0")" || exit 1
HERE="$(pwd)"
source "$HERE/common.sh" "$@"

echo "EU4 中文补丁 v$VERSION（Mac）安装"
echo "游戏位置：$GAME"
echo

[ -f "$HERE/libeu4cn.dylib" ] || fail "缺少 libeu4cn.dylib，请把整个文件夹解压后再运行。"
[ -f "$BIN" ] || fail "没找到游戏程序：$BIN
   如果游戏装在别的位置，请在终端里运行：bash install.command \"游戏文件夹路径\""
if pgrep -x eu4 >/dev/null 2>&1; then fail "游戏正在运行，请先退出游戏再安装。"; fi

cur="$(sha "$BIN")"
if [ "$cur" = "$SHA_ORIG" ]; then
  echo "· 识别到原版 1.37.5.0 游戏程序，准备加入补丁加载项……"
  tmp="$BIN.eu4cn-tmp"
  cp -p "$BIN" "$tmp" || fail "无法复制游戏程序（权限不足？）"
  echo "$HDR_B64" | b64 | put "$tmp" 16
  echo "$LC_B64"  | b64 | put "$tmp" "$LC_OFF"
  if [ "$(sha "$tmp")" != "$SHA_PATCHED" ]; then
    rm -f "$tmp"
    fail "修改后校验不通过，已放弃。游戏程序没有被改动。"
  fi
  if [ ! -f "$BACKUP" ]; then cp -p "$BIN" "$BACKUP" || { rm -f "$tmp"; fail "无法备份原版程序。"; }; fi
  mv -f "$tmp" "$BIN" && chmod +x "$BIN" || fail "替换游戏程序失败。"
  echo "· 已备份原版程序：$(basename "$BACKUP")"
elif [ "$cur" = "$SHA_PATCHED" ]; then
  echo "· 游戏程序之前已经装过补丁加载项，这次只更新补丁文件。"
else
  fail "游戏程序版本不对，没有做任何修改。
   这个补丁只支持 Steam 版 EU4 1.37.5.0（Mac）。
   如果刚更新过游戏，需要等补丁适配新版本；如果用 Steam「验证文件完整性」恢复过，请重新运行安装。"
fi

mkdir -p "$FW" || fail "无法创建 Frameworks 文件夹。"
cp -f "$HERE/libeu4cn.dylib" "$FW/libeu4cn.dylib" || fail "复制补丁文件失败。"
xattr -c "$FW/libeu4cn.dylib" 2>/dev/null
codesign -f -s - "$FW/libeu4cn.dylib" >/dev/null 2>&1

echo
echo "✅ 安装完成。"
echo
echo "以后直接从 Steam 启动 EU4 就行。请确认 Paradox 启动器的播放集里启用了"
echo "「Chinese Language Mod for 1.37」（可选再加「Chinese Language Supplementary Mod for 1.37」翻译动态地名）。"
echo "补丁运行日志在 文稿/Paradox Interactive/Europa Universalis IV/logs/eu4cn.log。卸载请运行同一文件夹里的「uninstall.command」。"
pause
