#include <Arduino.h>
#include <Audio.h>
#include <Wire.h>
#include <MIDI.h>

#include "control_tlv320aic3104.h"
#include "presets.h"
#include "VDI.h"

// GUItool: begin automatically generated code
AsyncAudioInputSPDIF3 spdif_async1; //xy=207,331
AudioInputI2S2 i2s2_2; //xy=250,209
AudioInputUSB usb1; //xy=276,426
AudioMixer4 mixer1; //xy=501,232
AudioMixer4 mixer2; //xy=502,305
AudioFilterBiquad biquad2; //xy=634,271
AudioFilterBiquad biquad1; //xy=715,220
AudioEffectFreeverb freeverb1; //xy=782,277
AudioMixer4 mixer3; //xy=955,252
AudioOutputI2S2 i2s2_1; //xy=1147,317
AudioOutputUSB usb2; //xy=1150,357
AudioConnection patchCord1(spdif_async1, 0, mixer1, 1);
AudioConnection patchCord2(spdif_async1, 0, mixer2, 1);
AudioConnection patchCord3(spdif_async1, 1, mixer1, 2);
AudioConnection patchCord4(spdif_async1, 1, mixer2, 2);
AudioConnection patchCord5(i2s2_2, 0, mixer1, 0);
AudioConnection patchCord6(i2s2_2, 1, mixer2, 0);
AudioConnection patchCord7(usb1, 0, mixer1, 3);
AudioConnection patchCord8(usb1, 1, mixer2, 3);
AudioConnection patchCord9(mixer1, biquad1);
AudioConnection patchCord10(mixer1, biquad2);
AudioConnection patchCord11(mixer2, 0, i2s2_1, 1);
AudioConnection patchCord12(mixer2, 0, usb2, 1);
AudioConnection patchCord13(biquad2, freeverb1);
AudioConnection patchCord14(biquad1, 0, mixer3, 0);
AudioConnection patchCord15(freeverb1, 0, mixer3, 1);
AudioConnection patchCord16(mixer3, 0, i2s2_1, 0);
AudioConnection patchCord17(mixer3, 0, usb2, 0);
// GUItool: end automatically generated code

AudioControlTLV320AIC3104 codec(1, true, AICMODE_I2S, 44100, 32);

// Midi interface connected to the VDI port
MIDI_CREATE_INSTANCE(HardwareSerial, Serial2, MIDI);
VDI vdi(&MIDI);

byte last_reg11 = 0;

void handleCodecState() {
    byte reg11 = codec.readRegister(11, 0);
    if (reg11 != last_reg11) {
        Serial.printf("Reg11: %02X\n", reg11);
        last_reg11 = reg11;
    }
}

void switchAccoustic(float gain) {
    mixer2.gain(2, 0.0); // Disable VDI -> loop
    mixer1.gain(1, 4.0 * gain); // Enable VDI -> output
    //codec.writeRegister(92, 0 << 7, 0); // LEFT_LINEOUT control
}

void switchElectric(float gain) {
    mixer2.gain(2, 4.0 * gain); // Enable VDI -> loop
    mixer1.gain(1, 0.0); // Disable VDI -> output
    //codec.writeRegister(92, 1 << 7, 0); // LEFT_LINEOUT control
}

int sysExTotalSizeVDI = 0;
int sysExTotalSizeUSB = 0;

void handleVdiSysEX(const byte* sysExData, uint16_t sysExSize, bool complete) {
    sysExTotalSizeVDI += sysExSize;
    if (complete) {
        Serial.printf("VDI: sysex %d bytes\n", sysExTotalSizeVDI);
        sysExTotalSizeVDI = 0;
    }
    else {
        Serial.printf(".");
    }
    usbMIDI.sendSysEx(sysExSize, sysExData, complete, 0);
}

void handleUSBSysEX(const byte* sysExData, uint16_t sysExSize, bool complete) {
    sysExTotalSizeUSB += sysExSize;
    if (complete) {
        Serial.printf("PC: sysex %d bytes\n", sysExTotalSizeUSB);
        sysExTotalSizeUSB = 0;
    }
    else {
        Serial.printf(",");
    }
    MIDI.sendSysEx(sysExSize, sysExData, complete);
}

bool vdiUp = false;
// 0705 1B $i get tuning preset for position
//
// 0705 7F 02 pickup config
// 0704 7F 03 pickup/pot wiring
// 0705 7F 04 pickup positions
// 0705 7F 05 strings
// 0705 7F 08 preset volume 6 bytes
// 0705 14    magnetics blend 12 bytes

void vdi_get_slot(uint8_t slot) {
    byte data[] = {
        0xF0, 0x00, 0x01, 0x0C, // Line6 sysex
        0x07, 0x05, // Variax JTV
        0x21, // Get slot
        slot, // Slot index
        0x09, 0x0C, 0x0C, 0x00, 0x00, 0x00, 0x0B, 0x0C, 0x0C, 0x00, 0x00, 0x00, // No idea
        0xF7 // End sysex
    };
    MIDI.sendSysEx(sizeof(data), data, true);
}

void vdi_init() {
    // 07 00 2A (wakeup)
    byte data[] = {0xF0, 0x00, 0x01, 0x0C, 0x07, 0x00, 0x2A, 0xF7};
    MIDI.sendSysEx(8, data, true);
}


void setup() {
    AudioMemory(16);

    // i2c bus
    Wire.begin();
    Wire.setSCL(19);
    Wire.setSDA(18);

    vdi.begin();
    vdi.OnPresetSwitch([](int preset) {
        Serial.printf("Model: %s\n", presets[preset].name);

        if (!presets[preset].loop) {
            switchAccoustic(presets[preset].gain);
            Serial.printf("Model %d: accoustic\n", preset);
        }
        else {
            switchElectric(presets[preset].gain);
            Serial.printf("Model %d: electric\n", preset);
        }
    });

    MIDI.setHandleSystemExclusive([](byte* sysExData, unsigned int sysExSize) {
        vdi.handleSysExVDI(sysExData, sysExSize);
    });
    usbMIDI.setHandleSystemExclusive([](const byte* sysExData, uint16_t sysExSize, bool complete) {
        vdi.handleSysExUSB(sysExData, sysExSize, complete);
    });

    delay(3000);
    Serial.println("\n\nVariaxBoard booted");
    Serial.println("Starting codec...");

    codec.setVerbose(2);
    codec.begin(6);
    codec.setPll(11289600, 1, 1, 7, 0);
    //codec.enablePll();
    Serial.printf("Debug: %02X %02X %02X %02X\n", codec.readRegister(1, 0), codec.readRegister(2, 0),
                  codec.readRegister(3, 0), codec.readRegister(4, 0));
    codec.inputMode(AIC_DIFF);
    //codec.enableLineOut(true, -1);

    CORE_PIN33_PADCONFIG = 0x8; // MCLK, low speed, drive strength at R0 (150 ohm).
    CORE_PIN4_PADCONFIG = 0x8; // BCLK
    CORE_PIN3_PADCONFIG = 0x8; // LRCLK
    CORE_PIN2_PADCONFIG = 0x8; // OUT1A

    codec.DACpower(DAC_100);

    if (!codec.enable(CH_BOTH)) {
        Serial.println("Failed to enable codec");
    }

    codec.enableLineOut(true);
    codec.volume(1.0);

    // Set the whole codec routing to a known state
    /*
    codec.writeRegister(14, 1<<3, 0); // Pseudo-differential headphones
    codec.writeRegister(37, (3 << 6) | 2, 0); // HPLOUT VCM drive, dac power up
    codec.writeRegister(38, (3 << 1), 0); // HPROUT is VCM input, enable short protection

    codec.writeRegister(15, 0x00, 0); // Left-ADC PGA gain mute
    codec.writeRegister(16, 0xFF, 0); // Right-ADC PGA gain mute
    codec.writeRegister(17, 0xFF, 0); // Disconnect MIC2 from Left-ADC
    codec.writeRegister(18, 0xFF, 0); // Disconnect MIC2 from Right-ADC
    codec.writeRegister(19, 1 << 7, 0); // LINE1L->L balanced mode, off
    codec.writeRegister(21, 1 << 7, 0); // LINE1R->L balanced mode, off
    codec.writeRegister(22, 1 << 7, 0); // LINE1L->R balanced mode, off
    codec.writeRegister(24, 1 << 7, 0); // LINE1R->R balanced mode, off

    codec.writeRegister(40, 11<<6, 0); // Output common mode voltage 1.8v
    codec.writeRegister(41, 0, 0); // Select path DAC_L1 and DAC_R1
    codec.writeRegister(81, (1<<7), 0); // Disable PGA_L to LEFT_LINEOUT
    //codec.writeRegister(82, 0xFF, 0); // DAC_L1 to LEFT_LINEOUT with +0dB gain
    codec.writeRegister(84, 0, 0); // PGA_R to LEFT_LINEOUT, disabled
    codec.writeRegister(85, 0, 0); // DAC_R1 to LEFT_LINEOUT, disabled
    codec.writeRegister(86, 1 | (1<<3) | (3 << 4), 0); // LEFT_LINEOUT control

    codec.writeRegister(93, 1 | (1<<3) | (0 << 4), 0); // RIGHT_LINEOUT control
    */

    codec.inputLevel(0, 0, 0);
    codec.inputMode(AIC_SINGLE, 0, 0);
    codec.AGCenable(false, 0, 0);

    // OUT1
    mixer1.gain(0, 0.0); // IN1
    mixer1.gain(1, 4.0); // VDI1
    mixer1.gain(2, 0.0); // VDI2
    mixer1.gain(3, 1.0); // USB

    // OUT2
    mixer2.gain(0, 0.0); // IN2
    mixer2.gain(1, 0.0); // VDI1
    mixer2.gain(2, 4.0); // VDI2
    mixer2.gain(3, 1.0); // USB

    // Reverb mix
    mixer3.gain(0, 1.0);
    mixer3.gain(1, 0.3);

    freeverb1.damping(0.5);
    freeverb1.roomsize(0.8);
    // EQ pre-filter
    biquad2.setLowShelf(0, 200, -1.0);
    biquad2.setLowShelf(1, 1000, 0);
    biquad2.setLowShelf(2, 1000, 0);
    biquad2.setLowShelf(3, 1000, 0);

    // DRY eq
    biquad1.setHighShelf(0, 5000, 3.0);
    biquad1.setLowShelf(1, 1000, 0);
    biquad1.setLowShelf(2, 1000, 0);
    biquad1.setLowShelf(3, 1000, 0);
}


void loop() {
    vdi.update();

    if (spdif_async1.isLocked() && !vdiUp) {
        // Guitar plugged in
        vdiUp = true;
        Serial.println("Connected VDI");
        Serial.printf("Samplerate is %f\n", spdif_async1.getInputFrequency());

        vdi_init();
    }
    if (vdiUp && !spdif_async1.isLocked()) {
        // Guitar unplugged
        vdiUp = false;
        Serial.println("Disconnected VDI");
    }
}
