//
// Created by maxmati on 4/18/15.
//

#pragma once

#include <map>
#include <libusb.h>

static const int A4TECH_VID = 0x09da;

static const int BLOODY_J95S_PID = 0xfee3;
static const int BLOODY_RT5_PID = 0x7f1b;
static const int BLOODY_V8M_PID = 0x1094;
static const int BLOODY_R8_PID = 0x7c10;
static const int BLOODY_V5_PID = 0x172A;
static const int BLOODY_V7_PID = 0xF613;
static const int BLOODY_V8_PID = 0x11F5;
static const int BLOODY_R7_PID = 0x1485;
static const int BLOODY_R8_1_PID = 0x14ee;
static const int BLOODY_R3_PID = 0x1a5a;
static const int BLOODY_AL9_PID = 0xf633;
static const int BLOODY_R70_PID = 0xf643;
static const int BLOODY_A7_PID = 0x7e36;
static const int BLOODY_A9_PID = 0x1003;
static const int BLOODY_A70_PID = 0x7ca8;

static const int COMPATIBLE_PIDS[] = {BLOODY_J95S_PID, BLOODY_RT5_PID, BLOODY_V8M_PID, BLOODY_R8_PID, BLOODY_V5_PID, BLOODY_V7_PID, BLOODY_V8_PID, BLOODY_R7_PID, BLOODY_R8_1_PID, BLOODY_R3_PID, BLOODY_AL9_PID, BLOODY_R70_PID, BLOODY_A7_PID, BLOODY_A9_PID, BLOODY_A70_PID};
static const size_t COMPATIBLE_PIDS_SIZE = sizeof(COMPATIBLE_PIDS)/sizeof(COMPATIBLE_PIDS[0]);

static const int A4TECH_MAGIC = 0x07;

static const int BACKLIGHT_OPCODE = 0x11;
static const int BACKLIGHT_WRITE = 0x80;
static const int BACKLIGHT_READ = 0x00;
static const int BACKLIGHT_MAX = 3;

// Makes the A70 store the backlight level (sent by Bloody WorkShop 8 after each change).
static const int SAVE_OPCODE = 0x0a;

// Key response (debounce time). The mouse expects the time in ms plus one.
static const int KEY_RESPONSE_OPCODE = 0x0c;
static const int KEY_RESPONSE_SUBCOMMAND = 0x06;
static const int KEY_RESPONSE_WRITE = 0x80;
static const int KEY_RESPONSE_READ = 0x00;
static const int KEY_RESPONSE_MAX = 16;

// Size of feature report 7 including the report id. The A70 uses 64 bytes, the older mice 72.
static const size_t REPORT_SIZE = 72;
static const size_t REPORT_SIZE_A70 = 64;


class Mouse {
public:
    ~Mouse();
    void init();
    void listDevices();
    bool selectDevice(int address);
    int setBackLightLevel(int level);
    // Returns the level or a negative value if it could not be read.
    int getBackLightLevel();
    bool supportsKeyResponse();
    int setKeyResponse(int ms);
    // Returns the time in ms or a negative value if it could not be read.
    int getKeyResponse();
private:
    std::map<int, libusb_device_handle*> devices;
    libusb_device_handle* currentDevice = nullptr;
    libusb_context* context = nullptr;

    int writeToMouse(uint8_t data[], size_t size);
    int readFromMouse(uint8_t* request, size_t requestSize,
                       uint8_t* response, size_t responseSize);

    void discoverDevices();

    int currentPid();
    size_t reportSize();

    bool isCompatibleDevice(libusb_device_descriptor &desc);
};
