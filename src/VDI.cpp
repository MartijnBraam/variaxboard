#include "VDI.h"

void VDI::handleSysExVDI(const byte* data, uint16_t len) {
    usbMIDI.sendSysEx(len, data, true, 0);
    if (len == 17 && data[0] == 0xF0 && data[1] == 0x7e && data[2] == 0x7f) {
        Serial.println("VDI: identity response");
        return;
    }
    if (len < 6) {
        Serial.printf("VDI: sysex %d bytes\n", len);
        return;
    }
    if (data[0] == 0xF0 && data[1] == 0x00 && data[2] == 0x01 && data[3] == 0x0C) {
        // Line6 vendor command
        auto product = data[5];
        auto cmd = data[6];
        switch (cmd) {
        default:
            Serial.printf("VDI: unknown command %d 0x%02X len %d\n", product, cmd, len - 7);
        }
    }
}

void VDI::handleSysExUSB(const byte* data, uint16_t len, bool complete) {
    if (sysExTotalSizeUSB == 0) {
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
        case VDI_CMD_GET_SLOT:
            {
                auto slot = data[7];
                auto val1 = get_u24(data + 8);
                auto val2 = get_u24(data + 8 + 6);
                Serial.printf("PC: read slot %d %d %d\n", slot, val1, val2);
            }
            break;
        case VDI_CMD_MIDI_OUTPUT:
            Serial.printf("PC: MIDI output %d\n", data[7]);
            break;
        case VDI_CMD_UNKNOWN_7F:
            {
                auto subcmd = data[7];
                switch (subcmd) {
                case 0:
                case 1:
                case 2:
                    {
                        // Pickup data, 0=bridge, 1=middle, 2=neck
                        Serial.printf("PC: set pickup %d\n", subcmd);
                    }
                    break;
                case 3:
                    {
                        // Wiring?
                    }
                    break;
                case 4:
                    {
                        // Pickup positions
                        auto a1 = get_u24(data + 8);
                        auto a2 = get_u24(data + 8 + 6);
                        auto a3 = get_u24(data + 8 + 12);

                        auto b1 = get_u24(data + 8 + 18);
                        auto b2 = get_u24(data + 8 + 24);
                        auto b3 = get_u24(data + 8 + 30);

                        auto c1 = get_u24(data + 8 + 36);
                        auto c2 = get_u24(data + 8 + 42);
                        auto c3 = get_u24(data + 8 + 48);

                        auto d1 = get_u24(data + 8 + 54);
                        auto d2 = get_u24(data + 8 + 60);
                        auto d3 = get_u24(data + 8 + 66);

                        Serial.printf("PC: pickup positions %d %d %d   %d %d %d   %d %d %d   %d %d %d\n", a1, a2, a3,
                                      b1, b2, b3, c1, c2, c3, d1, d2, d3);
                        doDiff(cmd << 8 | subcmd, data+8, len-8);
                    }
                    break;
                case 8:
                    {
                        auto volume = get_u24(data + 8);
                        Serial.printf("PC: preset volume %f\n", (float)volume / (float)MAXU24);
                        doDiff(cmd << 8 | subcmd, data, len);
                    }
                    break;
                default:
                    Serial.printf("PC: command 0x7F %02X: unknown subcommand\n", subcmd);
                }
            }
            break;
        default:
            Serial.printf("PC: unknown command %d 0x%02X len %d\n", product, cmd, len - 5);
        }
    }
}

void VDI::doDiff(uint32_t id, const byte* data, uint16_t len) {
    if (id == diffLast) {
        int firstDiff = -1;
        int lastDiff = -1;

        for (int i = 0; i < len; i++) {
            if (data[i] == diffBuff[i]) {
                Serial.printf("%02X ", data[i]);
            }
            else {
                if (firstDiff < 0) {
                    firstDiff = i;
                }
                lastDiff = i;
                Serial.printf("\033[1;31m%02X\033[0m ", data[i]);
            }
        }
        Serial.printf("\n");
        if (firstDiff >= 0) {
            Serial.printf("  diff %d-%d len %d\n", firstDiff, lastDiff, lastDiff - firstDiff + 1);
        }
    }
    diffLast = id;
    for (size_t i = 0; i < len; i++) {
        diffBuff[i] = data[i];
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
