VDI Protocol
============

All the interesting commands are SysEx vendor commands with the Line6 vendor id. The messages are all prefixed with
``F0 00 01 0C`` of which the last 3 bytes are the Line6 vendor ID.

On connection the Workbench application seems to just throw SysEx commands at the wall to see what responds, after that
the common prefix seems to be [07 05] where 7 probably means the protocol and 5 the product.

Following this is the command byte and the command data, some commands have a subcommand as the first data byte. An
example for command 0x21 with data 0x42 is: [F0 00 01 0C 07 05 21 42 F7]. The F7 is the termination byte for the SysEx
message.

Number encoding
---------------

The CPU in the Variax guitars is a DSP56300 which has 24-bit words. This makes all the hexdumps a bit weird because
nothing aligns to 32-bit boundaries anymore. Since the communication is over MIDI the other quirk is that all bytes
have to have the most significant bit unset because the top bit is used for framing information.

u24
^^^

It seems like the standard way to transmit a word over the wire is by encoding the 24 bits into 6 bytes
where only the lower nibble of every byte is used.

Tuning wheel
------------

The 12-position tuning wheel has customizable tunings. The LED in the wheel will
be white when the factory tuning is in there and blue when an user tuning is loaded.

Use command ``1B`` to request the tuning stored in one of the 12 positions

.. code:: SysEx

    F0 00 01 0C 07 05 1B $pos F7
    $pos is a number from 0-11 for the knob position

The response will be

.. code:: SysEx

    F0 00 01 0C 07 05 1B $pos $s1 $s2 $s3 $s4 $s5 $s6 $name F7
    $pos is a number from 0-11 for the knob position
    $s1..6 is the tuning offset constant as 6 bytes
    $name is the encoding of the tuning name that I haven't figured out

The tuning offset for each string is the two words that configure the detuner
algorithm and can be treated as constants for specific semitone offsets:

.. code:: OnlyNull

    -12  01 00 00 00 00 08
    -11  0B 0A 0A 0A 0A 08
    -10  06 05 05 05 05 09
    -9   01 00 00 00 00 0A
    -8   0B 0A 0A 0A 0A 0A
    -7   06 05 05 05 05 0B
    -6   00 00 00 00 00 0C
    -5   0B 0A 0A 0A 0A 0C
    -4   06 05 05 05 05 0D
    -3   00 00 00 00 00 0E
    -2   0B 0A 0A 0A 0A 0E
    -1   05 05 05 05 05 0F
    0    00 00 00 00 00 00
    1    0B 0A 0A 0A 0A 00
    2    05 05 05 05 05 01
    3    00 00 00 00 00 02
    4    0A 0A 0A 0A 0A 02
    5    05 05 05 05 05 03
    6    00 00 00 00 00 04
    7    0A 0A 0A 0A 0A 04
    8    05 05 05 05 05 05
    9    0F 0F 0F 0F 0F 05
    10   0A 0A 0A 0A 0A 06
    11   05 05 05 05 05 07
    12   0F 0F 0F 0F 0F 07

Preset volume
-------------

The preset volume encodes the output gain for that specific preset from -20dB
to +6dB

.. code:: SysEx

    F0 00 01 0C 07 05 7F 08 $volume F7
    $volume is an u24 encoded number for the gain
    0.25 is a 0dB gain

The guitar will not respond to this command.

Pickup blend
------------

The config utility has a slider called "Magnetics Blend" that sets the mix
between the signal of the magnetic pickups that match the current pickup
selector position, and the output of the pickup model for the current guitar.

.. code:: SysEx

    F0 00 01 0C 07 05 14 $model $magnetic F7
    $model is an u24 encoded gain for the generated signal
    $magnetic is an u24 encoded gain for the magnetic pickup

When dragging the slider up in the UI it will raise the $magnetic value
and lower the $model value linearly. The guitar will not respond to this
command.

Virtual pickup position
-----------------------

The position and angle for all the virtual pickups can be adjusted.

.. code:: SysEx

    F0 00 01 0C 07 05 7F $pickup TODO F7
    $pickup is 0 for bridge, 1 for middle and 2 for neck

Read preset slot
----------------

.. code:: SysEx

    F0 00 01 0C 07 05 21 $slot 09 0C 0C 00 00 00 0B 0C 0C 00 00 00 F7
    $slot is encoding the slot as an u8 from 0 to 53

The response:

.. code:: SysEx

    F0 00 01 0C 07 05 21 $slot 09 0C 0C 00 00 00 0B 0C 0C 00 00 00 0C 0C 0C 00 00 00 TODO F7
    $slot is encoding the slot as an u8 from 0 to 53
