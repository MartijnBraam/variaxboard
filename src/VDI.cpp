#include "VDI.h"

void VDI::handleSysExVDI(const byte* data, uint16_t len) {
    usbMIDI.sendSysEx(len, data, true, 0);
    if (len == 17 && data[0] == 0xF0 && data[1] == 0x7e && data[2] == 0x7f) {
        Serial.println("VDI: identity response");
        return;
    }
    if (len < 13) {
        Serial.printf("VDI: sysex %d bytes\n", len);
        return;
    }
    if (data[0] == 0xF0 && data[1] == 0x00 && data[2] == 0x01 && data[3] == 0x0C) {
        // Line6 vendor command
        auto product = data[4];
        auto cmd = data[5];
        switch (cmd) {
        default:
            Serial.printf("VDI: unknown command %d 0x%02X len %d\n", product, cmd, len - 11);
        }
    }
}

void VDI::handleSysExUSB(const byte* data, uint16_t len, bool complete) {
    if (sysExTotalSizeUSB == 0 && complete) {
        // Header packet
        printSysExUSB(data, len);
    }
    sysExTotalSizeUSB += len;
    if (complete) {
        sysExTotalSizeUSB = 0;
    }
    else {
        Serial.printf(",");
    }
    vdiPort->sendSysEx(len, data, complete);
}

// Get a 24 bit value from MIDI. The CPU operates at 24 bit ints and midi bytes
// are actually 7 bits so only the lower nibble is used to pack 24 bits in
// the 6 bytes from the sysex. This could've been a lot more efficient...
uint32_t get_u24(const unsigned char* data) {
    uint32_t val = 0;
    for (size_t i = 0; i < 6; i++) {
        val |= data[i] << (i * 4);
    }
    return val;
}

void VDI::printSysExUSB(const byte* data, uint16_t len) {
    if (len < 2) {
        return;
    }
    if (data[0] != 0xF0) {
        return;
    }
    if (data[1] == 0x7E) {
        // MIDI Universal Non-realtime messages
        if (data[2] == 0x06 && data[3] == 0x01) {
            Serial.println("PC: identity request");
        }
        else {
            Serial.println("PC: unknown universal command");
        }
        return;
    }
    if (data[1] == 0x00 && data[2] == 0x01 && data[3] == 0x0C) {
        auto handshake = data[4];
        if (handshake != 0x07) {
            Serial.printf("PC: unknown handshake %d\n", handshake);
        }
        auto product = data[5];
        if (product != 0 && product != 1 && product != 4 && product != 5) {
            Serial.printf("PC: unknown product %d\n", product);
            return;
        }
        auto cmd = data[6];
        switch (cmd) {
        case VDI_CMD_MAGNETICS_BLEND:
            {
                auto model = get_u24(data + 7);
                auto magnetics = get_u24(data + 7 + 6);
                Serial.printf("PC: magnetics blend: model %f magnetics %f\n", (float)model / (float)MAXI24,
                              (float)magnetics / (float)MAXI24);
            }
            break;
        case VDI_CMD_UNKNOWN_18:
            Serial.printf("PC: command 0x18 %02X %02X\n", data[7], data[8]);
            break;
        case VDI_CMD_MIDI_OUTPUT:
            Serial.printf("PC: MIDI output %d\n", data[7]);
            break;
        default:
            Serial.printf("PC: unknown command %d 0x%02X len %d\n", product, cmd, len - 5);
        }
    }
}

void VDI::begin() {
    vdiPort->begin(MIDI_CHANNEL_OMNI);
}

void VDI::update() {
    if (vdiPort->read()) {
        byte type = vdiPort->getType();
        byte channel = vdiPort->getChannel();
        byte data1 = vdiPort->getData1();
        byte data2 = vdiPort->getData2();

        if (type == midi::ProgramChange) {
            this->_onPresetSwitch(data1);
        }

        //if (type != midi::SystemExclusive) {
        //    // Normal messages, simply give the data to the usbMIDI.send()
        //    usbMIDI.send(type, data1, data2, channel, 0);
        //    Serial.printf("VDI: %d ch:%d   %d %d\n", type, channel, data1, data2);
        //}
    }
    usbMIDI.read();
}
