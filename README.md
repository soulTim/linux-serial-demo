# serial_demo
========================================

########## 环境依赖
- Linux 系统（Ubuntu 18.04+ 等主流发行版）
- gcc 编译器
- socat（用于创建虚拟串口链路）
- minicom（用于串口调试）


########## 目录结构描述
```
serial_demo/
├── include/
│   └── serial.h          // 串口库头文件（函数声明、宏定义）
├── src/
│   ├── serial.c         // 串口库实现（核心功能代码）
│   └── main.c           // 测试程序（演示双向通信）
├── build/               // 编译输出目录（自动生成可执行文件）
└── README.md           // 项目说明文档
```

########## 部署步骤
1. 定位到共享文件夹或下载文件夹
   ```bash
   cd /mnt/hgfs/gongxiang/portfolio/serial_demo
   https://github.com/soulTim/linux-serial-demo.git
   ```

2. 编译项目
   ```bash
   gcc ./src/*.c -I./include -o build/serial_demo -Wall -g
   ```

3. 建立虚拟串口链路（新终端执行）
   ```bash
   socat -d -d pty,raw,echo=0 pty,raw,echo=0
   ```
   记录输出的设备路径（如 `/dev/pts/1` 和 `/dev/pts/2`）

4. 启动串口调试工具（新终端执行，可选）
   ```bash
   sudo minicom -D /dev/pts/2 -b 115200
   ```
   - 关闭硬件流控：`Ctrl+A` → `O` → `F`
   - 开启本地回显：`Ctrl+A` → `E`

5. 运行串口 Demo
   ```bash
   chmod +x build/serial_demo
   ./build/serial_demo
   ```
