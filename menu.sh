#!/bin/bash

# 显示菜单
show_menu() {
    clear
    echo "================================"
    echo "    EDC2025 Docker 管理菜单"
    echo "================================"
    echo "1. 启动服务 (start.sh)"
    echo "2. 进入容器 (ath.sh)"
    echo "3. 停止服务 (stop.sh)"
    echo "4. 退出"
    echo "================================"
}

# 启动服务
start_service() {
    echo "正在启动服务..."
    export DISPLAY=:0
    xhost + local:root
    docker-compose up -d
    echo "服务已启动!"
    read -p "按任意键继续..."
}

# 进入容器
attach_container() {
    echo "正在进入 hik_ros2 容器..."
    docker-compose exec hik_ros2 /bin/bash
}

# 停止服务
stop_service() {
    echo "正在停止服务..."
    docker-compose stop
    echo "服务已停止!"
    read -p "按任意键继续..."
}

# 主循环
while true; do
    show_menu
    read -p "请选择操作 [1-4]: " choice
    
    case $choice in
        1)
            start_service
            ;;
        2)
            attach_container
            ;;
        3)
            stop_service
            ;;
        4)
            echo "退出程序..."
            exit 0
            ;;
        *)
            echo "无效选择，请重新输入!"
            read -p "按任意键继续..."
            ;;
    esac
done
