# Test plan (disposable Ubuntu VM only)

1. `make` — compiler should build the executable.
2. `sudo ./mini_container ./rootfs /bin/hostname` — expect `mini-container`.
3. `sudo ./mini_container ./rootfs /bin/bash` then `echo $$` — expect PID 1 normally.
4. Inside: `cat /etc/os-release` — should show the rootfs Ubuntu release.
5. `sudo ./mini_container ./rootfs /bin/sh -c 'exit 7'` — host shell should receive exit code 7 (`echo $?`).
