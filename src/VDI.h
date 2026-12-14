#pragma once
#include <MIDI.h>

#define MAXU24 (0xFFFFFF)
#define MAXI24 (0xFFFFFF >> 1)

#define VDI_CMD_MAGNETICS_BLEND (0x14)
#define VDI_CMD_UNKNOWN_18 (0x18)
#define VDI_CMD_MIDI_OUTPUT (0x2A)

class VDI {
    void (*_onPresetSwitch)(int index);
    uint16_t sysExTotalSizeUSB;

    void printSysExUSB(const byte* data, uint16_t len);

public:
    midi::MidiInterface<midi::SerialMIDI<HardwareSerial>>* vdiPort;

    VDI(midi::MidiInterface<midi::SerialMIDI<HardwareSerial>>* port) {
        vdiPort = port;
        _onPresetSwitch = nullptr;
    }

    void begin();

    void update();

    void OnPresetSwitch(void (*onPresetSwitch)(int index)) {
        _onPresetSwitch = onPresetSwitch;
    }

    void handleSysExVDI(const byte* sysExData, uint16_t sysExSize);
    void handleSysExUSB(const byte* sys_ex_data, uint16_t uint16, bool complete);
};
