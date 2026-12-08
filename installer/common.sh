# 安装/卸载共用的设置（不要单独运行）
VERSION="1.4"
SHA_ORIG="bfb1f9dade119cb3adee4f595593df3983d9b7c3b480d3c2e2cb92e7576a7dbf"
SHA_PATCHED="c245b844a0388534f479baab605bdae7e52d23d986243a6855ccde9c693e72f1"
HDR_ORIG_B64="JgAAAFgUAAA="
HDR_B64="JwAAAKAUAAA="
LC_B64="GAAAgEgAAAAYAAAAAgAAAAAAAQAAAAEAQGV4ZWN1dGFibGVfcGF0aC8uLi9GcmFtZXdvcmtzL2xpYmV1NGNuLmR5bGliAAAA"
LC_OFF=5240
LC_LEN=72

GAME="${1:-$HOME/Library/Application Support/Steam/steamapps/common/Europa Universalis IV}"
APP="$GAME/eu4.app"
BIN="$APP/Contents/MacOS/eu4"
FW="$APP/Contents/Frameworks"
BACKUP="$BIN.orig-1.37.5.0"

pause() { echo; read -n 1 -s -r -p "按任意键关闭窗口……"; echo; }
fail()  { echo; echo "❌ $1"; pause; exit 1; }
sha()   { shasum -a 256 "$1" | awk '{print $1}'; }
if echo QQ== | base64 -D >/dev/null 2>&1; then B64DEC="base64 -D"; else B64DEC="base64 -d"; fi
b64()   { $B64DEC; }

# 在 $1 文件的第 $2 字节处写入（标准输入的内容）
put() { dd of="$1" bs=1 seek="$2" conv=notrunc 2>/dev/null; }
