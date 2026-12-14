#pragma once
#include <MIDI.h>

#define MAXU24 (0xFFFFFF)
#define MAXI24 (0xFFFFFF >> 1)

#define VDI_CMD_MAGNETICS_BLEND (0x14)
#define VDI_CMD_UNKNOWN_18 (0x18)
#define VDI_CMD_GET_SLOT (0x21)
#define VDI_CMD_MIDI_OUTPUT (0x2A)
#define VDI_CMD_UNKNOWN_43 (0x43)
#define VDI_CMD_UNKNOWN_7F (0x7F)

class VDI {
    void (*_onPresetSwitch)(int index);
    uint16_t sysExTotalSizeUSB;

    uint32_t diffLast;
    uint8_t diffBuff[128];

    void printSysExUSB(const byte* data, uint16_t len);
    void doDiff(uint32_t id, const byte* data, uint16_t len);

public:
    midi::MidiInterface<midi::SerialMIDI<HardwareSerial>>* vdiPort;

    VDI(midi::MidiInterface<midi::SerialMIDI<HardwareSerial>>* port) {
        vdiPort = port;
        _onPresetSwitch = nullptr;
        diffLast = 0;
        for (unsigned char& b : diffBuff) {
            b = 0;
        }
    }

    void begin();

    void update();

    void OnPresetSwitch(void (*onPresetSwitch)(int index)) {
        _onPresetSwitch = onPresetSwitch;
    }

    void handleSysExVDI(const byte* sysExData, uint16_t sysExSize);
    void handleSysExUSB(const byte* sys_ex_data, uint16_t uint16, bool complete);
};
