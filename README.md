# 小星野内核

小米 MIX Flip 一代（ruyi，SM8650）GKI 内核构建与 EPSS LUT 转储模块。

- 内核：ACK android14-6.1，固定提交 14047afecd8bfcb7685edf2d88bb65bbffa31f25（6.1.157-android14-11-g14047afecd8b-ab16012876，与原厂 OS4.0.3.0.XNICNXM 一致）
- build-kernel.yml：构建 GKI 内核 Image
- build-lutdump.yml：构建只读 EPSS LUT 转储模块 lutdump.ko
