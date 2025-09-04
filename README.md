# EDC2025

2025全国大学生电子设计大赛C题视觉代码 国二代码开源

## 环境

- Ubuntu 22.04
- [海康相机驱动](MVS)
- ROS2 Humble

## 依赖
```bash
sudo apt install    \ 
    ros-humble-image-transport \
    ros-humble-cv-bridge \
    ros-humble-camera-info-manager \
    ros-humble-image-common
```
## 部署

```bash
# 拉取源码
git clone git@gitee.com:slime0rimiru0/edc2025.git
cd edc2025
# 下载依赖
rosdep install --from-paths src --ignore-src -r -y
# 编译
colcon build --symlink-install 
# 运行
. install/setup.bash 
ros2 launch main_bridge main.launch.py 
```

## 赛前调试

- 标定海康相机，将结果放在[camera_info.yaml](src/hik_camera_ros2_driver/config/camera_info.yaml)
- 修改曝光参数，知道能稳定识别边框
- 测距时的 D 如果与测量值存在一个稳定差值，修改 pnp 稳态误差 [errors](src/detect_cpp/config/params.yaml)给 D 手动补偿，单位毫米
- 修改[main.launch.py]中的串口路径`serial_port`,把`/dev/ttyUSB0`改成自己的串口

## 自启动

修改[自启动文件](src/upstart/up_start.sh)中的`/home/a/edc2025/install/setup.bash`为自己的`edc2025/install/setup.bash`的绝对路径，改完后运行以下命令开启自启动

```bash
cd src/upstart/
sudo chmod +x ./register_service.sh
sudo ./register_service.sh
```

关闭自启动

```bash
sudo systemctl stop edc.service 
sudo systemctl disable edc.service 
```

## CH340 找不到串口问题

```bash
# 完成后重新拔插串口
sudo apt remove brltty
```

## 串口权限问题

```bash
sudo nano /etc/udev/rules.d/usb.rules

# ttyUSB* 指所有 ttyUSB前缀的设备，
# rm_usb0 把 ttyUSB* 都连接到  rm_usb0
KERNEL=="ttyUSB*", MODE:="0777", SYMLINK+="rm_usb0"
```
