a4tech-bloody-linux-driver
====================

Linux driver for a4tech bloody mouse series.
This tool allows setting backlight level of A4TECH wired mouse (USB connected), e.g. A4TECH V7M.
On the Bloody A70 it can also set the key response (debounce) time.

# Build instructions
## Fedora 29
```
dnf install gcc-c++ cmake libusbx-devel
git clone https://github.com/maxmati/a4tech-bloody-linux-driver
cd ./a4tech-bloody-linux-driver
cmake .
make
```

## Add new bloody devices

1. Get USB PID of device:
```
~$ lsusb -d 09da: | cut -d ' ' -f6 | cut -d ':' -f2
```

2. Add that PID to Mouce.h & Mouce.cpp

Mouse.h: add line with PID and add name to COMPATIBLE_PIDS variable as all the other mouses.

Mouse.cpp: add 3 lines: case, name and break; as all the other mouses.


## Run
```
sudo ./bloody
Available devices:
36:Bloody V7
Enter device address: 36
Current backlight level: 3
Select backlight level(0-3, -1 to keep):0
```

On the Bloody A70 there is a second prompt for the key response time:
```
Current key response (ms): 5
Select key response in ms(0-16, -1 to keep):8
```

A lower key response makes clicks register faster, but a worn switch may then double-click.

"unknown" is shown if the mouse does not return a usable current value; setting a new one is still possible.

## Bloody A70 protocol

Captured from Bloody WorkShop 8. Commands are 64 byte feature reports (id 7) on interface 2, padded with zeros:

| Command | Bytes |
| --- | --- |
| Set backlight | `07 11 00 00 80 00 00 00 LL`, LL = level 0-3 |
| Save, sent after setting the backlight | `07 0A` |
| Set key response | `07 0C 00 00 00 00 00 00 06 80 TT`, TT = time in ms + 1 |

WorkShop never reads these two settings back. The driver reads them by sending the same command with the `80`
replaced by `00`, which is how the older mice and other A70 commands work. Reading them this way was not part of
the capture and still needs to be confirmed on an A70.

WorkShop stores the key response permanently by rewriting a checksummed settings page in the mouse. The driver does not
do that, so the setting may have to be applied again after reconnecting the mouse.
