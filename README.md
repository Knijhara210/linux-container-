# MiniContainer — simplified Linux container in C

This is an educational Linux container prototype, not Docker and not a production-secure runtime.

## Implements
- PID namespace (`CLONE_NEWPID`)
- UTS namespace and isolated hostname
- Mount namespace and private mount propagation
- Separate root filesystem using bind mount + `pivot_root()`
- Fresh `/proc` mount
- Executes a command and returns its exit status

## Not implemented
Networking, user namespaces/UID mapping, cgroups, capability dropping, seccomp, image layers, daemon/orchestration.

## Requirements
- 64-bit Ubuntu Linux recommended (Ubuntu 24.04 LTS)
- GCC, Make, debootstrap
- Root privileges for namespace/mount operations
- Internet for initial rootfs download
- VS Code + Microsoft C/C++ extension (optional)

Use a disposable Ubuntu VM (VirtualBox/VMware recommended on Windows). WSL2 feature support can vary.

## Install
```bash
sudo apt update
sudo apt install build-essential debootstrap gdb git -y
```

Open this folder in VS Code. Then from its terminal:

```bash
chmod +x scripts/create-rootfs.sh
sudo ./scripts/create-rootfs.sh ./rootfs
make
sudo ./mini_container ./rootfs /bin/bash
```

Inside the container:
```bash
hostname
echo $$
ps
cat /etc/os-release
exit
```
Expected hostname: `mini-container`. The shell should normally be PID 1 in its new PID namespace.

Run one command:
```bash
sudo ./mini_container ./rootfs /bin/hostname
```

Clean compiled binary:
```bash
make clean
```

Remove downloaded rootfs only when no container is running:
```bash
sudo rm -rf ./rootfs/*
```

## Safety and limitations
This prototype runs as root and does not drop capabilities or apply seccomp/cgroups. Only run it in a disposable VM with a trusted root filesystem. Do not run untrusted workloads. It is not a security boundary or production replacement for Docker.

## Architecture
Host -> clone(PID, UTS, mount namespaces) -> make mounts private -> set hostname -> bind rootfs -> pivot_root -> detach old root -> mount proc -> exec command.

## Viva summary
“MiniContainer is a simplified Linux container prototype written in C. It creates a process in new PID, UTS and mount namespaces with `clone()`, isolates mount propagation, changes the process root using `pivot_root()`, mounts a new `/proc`, and executes a command. It demonstrates core container concepts while omitting networking, cgroups, user namespaces, capability management and seccomp.”
