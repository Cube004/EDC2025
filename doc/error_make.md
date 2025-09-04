## 编译时卡死

限制编译核心数和线程数
```bash
MAKEFLAGS="-j2" colcon build --parallel-workers 2

MAKEFLAGS="-j2" colcon build --packages-select vision_measurement_gui --parallel-workers 2
```