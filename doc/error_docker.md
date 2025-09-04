# Arm64 常见问题

## 无法启动docker核心
```bash
# 手动运行dockerd查看详细输出
sudo /usr/bin/dockerd --debug
```

```bash
DEBU[2025-07-30T16:53:29.083259333+08:00] /usr/sbin/iptables, [--wait -t nat -D OUTPUT] 
DEBU[2025-07-30T16:53:29.086188211+08:00] /usr/sbin/iptables, [--wait -t nat -F DOCKER] 
DEBU[2025-07-30T16:53:29.134591192+08:00] /usr/sbin/iptables, [--wait -t nat -X DOCKER] 
DEBU[2025-07-30T16:53:29.190623467+08:00] daemon configured with a 15 seconds minimum shutdown timeout 
DEBU[2025-07-30T16:53:29.190705643+08:00] start clean shutdown of all containers with a 15 seconds timeout... 
INFO[2025-07-30T16:53:29.192581525+08:00] stopping event stream following graceful shutdown  error="<nil>" module=libcontainerd namespace=moby
DEBU[2025-07-30T16:53:29.192618529+08:00] Cleaning up old mountid : start.             
DEBU[2025-07-30T16:53:29.200644494+08:00] Cleaning up old mountid : done.              
INFO[2025-07-30T16:53:29.202431074+08:00] stopping event stream following graceful shutdown  error="context canceled" module=libcontainerd namespace=plugins.moby
failed to start daemon: Error initializing network controller: error obtaining controller instance: failed to register "bridge" driver: failed to add jump rules to ipv4 NAT table: failed to append jump rules to nat-PREROUTING:  (iptables failed: iptables --wait -t nat -A PREROUTING -m addrtype --dst-type LOCAL -j DOCKER: iptables v1.8.7 (nf_tables):  CHAIN_ADD failed (No such file or directory): chain PREROUTING
 (exit status 4))
sunrise@ubuntu:~/code/edc2025$ 
```

```bash
# 查看所有可用的iptables alternatives
sunrise@ubuntu:~/code/edc2025$ sudo update-alternatives --display iptables

iptables - auto mode
link best version is /usr/sbin/iptables-nft
link currently points to /usr/sbin/iptables-nft
link iptables is /usr/sbin/iptables
slave iptables-restore is /usr/sbin/iptables-restore
slave iptables-save is /usr/sbin/iptables-save
/usr/sbin/iptables-legacy - priority 10
slave iptables-restore: /usr/sbin/iptables-legacy-restore
slave iptables-save: /usr/sbin/iptables-legacy-save
/usr/sbin/iptables-nft - priority 20
slave iptables-restore: /usr/sbin/iptables-nft-restore
slave iptables-save: /usr/sbin/iptables-nft-save
```

```bash
# 切换iptables到legacy版本
sudo update-alternatives --set iptables /usr/sbin/iptables-legacy
sudo update-alternatives --set ip6tables /usr/sbin/ip6tables-legacy
```

## 内核版本太低无法启动 docker 容器

解决思路: 如果 cgroup v2 不是硬性要求，可以切换回 cgroup v1（例如通过添加 systemd.unified_cgroup_hierarchy=0 内核启动参数）。如果是硬性要求，请使用更新的内核版本。

尝试切换到 cgroup v1。

根据你的引导方式确认修改方法。这里以uboot为例子

```bash
cd /boot
sudo cp boot.cmd boot.cmd.backup
sudo cp boot.scr boot.scr.backup

sudo nano /boot/boot.cmd


```

找到这一行： setenv bootargs

```bash
# 例如
setenv bootargs "console=tty1 console=ttyS0,921600 video=hobot:x3sdb-hdmi ${rootfs_args} ${flash_partitions}"
```
修改为
```bash
setenv bootargs "console=tty1 console=ttyS0,921600 video=hobot:x3sdb-hdmi ${rootfs_args} ${flash_partitions} systemd.unified_cgroup_hierarchy=0"
```

```bash
# 重新编译
cd /boot
sudo mkimage -C none -A arm -T script -d boot.cmd boot.scr
```

最后重启即可

```bash
# 最终效果
sunrise@ubuntu:~/code/edc2025$ mount | grep cgroup
tmpfs on /sys/fs/cgroup type tmpfs (ro,nosuid,nodev,noexec,size=4096k,nr_inodes=1024,mode=755)
cgroup2 on /sys/fs/cgroup/unified type cgroup2 (rw,nosuid,nodev,noexec,relatime,nsdelegate)
cgroup on /sys/fs/cgroup/systemd type cgroup (rw,nosuid,nodev,noexec,relatime,xattr,name=systemd)
cgroup on /sys/fs/cgroup/freezer type cgroup (rw,nosuid,nodev,noexec,relatime,freezer)
cgroup on /sys/fs/cgroup/cpu,cpuacct type cgroup (rw,nosuid,nodev,noexec,relatime,cpu,cpuacct)
cgroup on /sys/fs/cgroup/devices type cgroup (rw,nosuid,nodev,noexec,relatime,devices)
cgroup on /sys/fs/cgroup/blkio type cgroup (rw,nosuid,nodev,noexec,relatime,blkio)
cgroup on /sys/fs/cgroup/memory type cgroup (rw,nosuid,nodev,noexec,relatime,memory)
cgroup on /sys/fs/cgroup/net_cls type cgroup (rw,nosuid,nodev,noexec,relatime,net_cls)
cgroup on /sys/fs/cgroup/perf_event type cgroup (rw,nosuid,nodev,noexec,relatime,perf_event)
cgroup on /sys/fs/cgroup/cpuset type cgroup (rw,nosuid,nodev,noexec,relatime,cpuset)
cgroup on /sys/fs/cgroup/pids type cgroup (rw,nosuid,nodev,noexec,relatime,pids)
sunrise@ubuntu:~/code/edc2025$ cat /proc/cmdline | grep systemd.unified_cgroup_hierarchy
earlycon loglevel=8 kgdboc=ttyS0  console=tty1 console=ttyS0,921600 video=hobot:x3sdb-hdmi rootfstype=ext4 rw rootwait root=/dev/mmcblk2p2 ubi.mtd=2,2048 mtdparts=hr_nand.0:6291456@0x0(miniboot),2097152@0x600000(env)  systemd.unified_cgroup_hierarchy=0
```