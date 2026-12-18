# 《小镇里的花》· 花冠

以华晨宇《日出演唱会特辑》版《小镇里的花》为配乐的原创动画 MV。全长 5 分 13 秒，24 fps。母亲发间的花化作红线，牵引白鹤越过山河和野火。花最终落在孩子的红围巾上。

![花冠](artwork/花冠.jpg)

## 下载成片

- [1080p 高清版（398 MB）](https://media.githubusercontent.com/media/carry-yu-0239/flower/main/video/flower-1080p.mp4)
- [720p 轻量版（125 MB）](https://media.githubusercontent.com/media/carry-yu-0239/flower/main/video/flower-720p.mp4)
- 高码率版（2.3 GB）分为[第一卷](https://media.githubusercontent.com/media/carry-yu-0239/flower/main/video/flower-master.mp4.part01)和[第二卷](https://media.githubusercontent.com/media/carry-yu-0239/flower/main/video/flower-master.mp4.part02)

视频存储在 Git LFS 中。也可以安装 Git LFS 后执行 `git lfs pull` 获取。视频内置可选简体中文字幕，也可单独下载[字幕文件](artwork/小镇里的花.srt)。

将高码率版的两个分卷下载到同一目录，再按顺序合并。

```bash
cat flower-master.mp4.part01 flower-master.mp4.part02 > flower-master.mp4
```

Windows 命令提示符可用 `copy /b flower-master.mp4.part01+flower-master.mp4.part02 flower-master.mp4`。视频及分卷的 SHA-256 校验值见 [SHA256SUMS.txt](SHA256SUMS.txt)。

## 重新渲染

需要 Linux、支持 C++17 的 GCC、FFmpeg（带 libx264）和安装了 NumPy、SciPy 的 Python 3。请使用制作时同一版本的 MP3 配乐。渲染需要数 GB 可用空间，输出保存在 `work/`。

```bash
./render.sh "/path/to/华晨宇 - 小镇里的花.mp3"
```

`render/` 包含 C++ 画面渲染器、Python 音频分析和字幕脚本，以及分段编码和合成脚本。
