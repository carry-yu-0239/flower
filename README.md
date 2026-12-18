# 《小镇里的花》· 花冠

以华晨宇《日出演唱会特辑》版《小镇里的花》为配乐的原创动画 MV。全长 5 分 13 秒，24 fps。母亲发间的花化作红线，牵引白鹤越过山河和野火。花最终落在孩子的红围巾上。

![花冠](artwork/花冠.jpg)

[下载成片](https://github.com/carry-yu-0239/flower/releases/tag/v1.0.0)。Release 包含 1080p、720p 和高码率版。视频内置可选简体中文字幕。[字幕文件](artwork/小镇里的花.srt)也可以单独下载。

## 重新渲染

需要 Linux、支持 C++17 的 GCC、FFmpeg（带 libx264）和安装了 NumPy、SciPy 的 Python 3。请使用制作时同一版本的 MP3 配乐。渲染需要数 GB 可用空间，输出保存在 `work/`。

```bash
./render.sh "/path/to/华晨宇 - 小镇里的花.mp3"
```

`render/` 包含 C++ 画面渲染器、Python 音频分析和字幕脚本，以及分段编码和合成脚本。
