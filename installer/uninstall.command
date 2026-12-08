#!/bin/bash
# EU4（Mac 版 1.37.5.0）中文补丁 —— 卸载
cd "$(dirname "$0")" || exit 1
HERE="$(pwd)"
source "$HERE/common.sh" "$@"

echo "EU4 中文补丁 v$VERSION（Mac）卸载"
echo "游戏位置：$GAME"
echo

[ -f "$BIN" ] || fail "没找到游戏程序：$BIN"
if pgrep -x eu4 >/dev/null 2>&1; then fail "游戏正在运行，请先退出游戏再卸载。"; fi

cur="$(sha "$BIN")"
if [ "$cur" = "$SHA_PATCHED" ]; then
  tmp="$BIN.eu4cn-tmp"
  if [ -f "$BACKUP" ] && [ "$(sha "$BACKUP")" = "$SHA_ORIG" ]; then
    cp -p "$BACKUP" "$tmp" || fail "无法读取备份。"
  else
    cp -p "$BIN" "$tmp" || fail "无法复制游戏程序。"
    echo "$HDR_ORIG_B64" | b64 | put "$tmp" 16
    head -c "$LC_LEN" /dev/zero | put "$tmp" "$LC_OFF"
  fi
  [ "$(sha "$tmp")" = "$SHA_ORIG" ] || { rm -f "$tmp"; fail "还原校验不通过，已放弃。可以用 Steam「验证游戏文件完整性」恢复原版。"; }
  mv -f "$tmp" "$BIN" && chmod +x "$BIN" || fail "还原游戏程序失败。"
  echo "· 游戏程序已还原为原版。"
elif [ "$cur" = "$SHA_ORIG" ]; then
  echo "· 游戏程序本来就是原版。"
else
  echo "· 游戏程序不是补丁认识的版本（可能已被 Steam 更新或验证过），不做改动。"
fi

rm -f "$FW/libeu4cn.dylib" && echo "· 已删除补丁文件。"
[ -f "$BACKUP" ] && [ "$(sha "$BIN")" = "$SHA_ORIG" ] && rm -f "$BACKUP" && echo "· 已删除备份。"

echo
echo "✅ 卸载完成。"
pause
