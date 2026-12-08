# 実ライブラリをリンクする。
# 親の makepart.mk が先に評価されるため、先頭へ加え、実ライブラリ、ws2_32 の順を保つ。
LIBS := process_orchestration cplat_ipc cplat $(LIBS)
