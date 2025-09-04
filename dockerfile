FROM arm64v8/ros:humble-perception-jammy

USER root

RUN echo 'source /opt/ros/humble/setup.bash' >> /root/.bashrc && \
    echo 'source /opt/ros/humble/setup.bash' >> /etc/bash.bashrc

# 设置代理
# ENV http_proxy=http://192.168.0.100:7890
# ENV https_proxy=http://192.168.0.100:7890

RUN apt-get update
RUN apt-get install -y \
    build-essential libusb-1.0-0-dev libglfw3-dev git \
    libgtk-3-dev autoconf automake libtool pkg-config udev usbutils \
    python3-dev python3-pip \
    libudev-dev
    

# 安装Sdk
COPY ./MVS ./tmp/sdk
WORKDIR /tmp/MVS
RUN apt install -y ./MvCamCtrlSDK_Runtime-4.5.0_aarch64_20241128.deb && \
    apt install -y ./MVS-3.0.1_aarch64_20241128.deb

RUN apt install -y ros-humble-foxglove-bridge

COPY ./font/wqy-microhei.ttc /tmp
RUN mkdir -p /usr/share/fonts/opentype/wqy-microhei && \
    cp /tmp/wqy-microhei.ttc /usr/share/fonts/opentype/wqy-microhei && \
    fc-cache -fv

EXPOSE 8765
