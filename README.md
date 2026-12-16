# Arduino Joystick LED Controller

A simple Arduino Uno project that uses a joystick to select between
red, yellow, and green LEDs. The joystick's push button uses a hardware
interrupt to turn the LEDs off or back on.

## Features

- Move up to cycle: red → yellow → green → red.
- Move down to cycle in reverse.
- Return the joystick to centre before selecting again.
- Press the joystick to switch the LEDs off or on.
- View the LED status in Serial Monitor at 9600 baud.

## Components

| Component | Quantity |
|---|---:|
| Arduino Uno | 1 |
| Joystick module with push button | 1 |
| Red LED | 1 |
| Yellow LED | 1 |
| Green LED | 1 |
| 220–330 Ω resistor | 3 |
| Breadboard | 1 |
| Jumper wires | As required |

## Wiring

| Component connection | Arduino Uno |
|---|---|
| Joystick VCC | 5V |
| Joystick GND | GND |
| Joystick VRy | A1 |
| Joystick SW | D2 |
| Red LED anode through a resistor | D6 |
| Yellow LED anode through a resistor | D9 |
| Green LED anode through a resistor | D10 |
| All LED cathodes | GND |

Joystick VRx is unused. Each LED requires its own series resistor.

## How it works

The Arduino reads the joystick's vertical position using `analogRead()`.
The reading ranges from 0 to 1023, with the centre normally near 512.

Moving the joystick beyond a threshold changes the selected colour.
The program waits for the joystick to return to centre before allowing
another change.

The selected LED lights immediately when the LEDs are enabled.
While disabled, the selection can still change, but all LEDs remain off.

## Hardware interrupt

The joystick button is connected to D2 and configured with
`INPUT_PULLUP`. The input is HIGH when released and LOW when pressed.

The interrupt is configured as follows:

```cpp
attachInterrupt(
  digitalPinToInterrupt(JOY_BUTTON),
  joystickClicked,
  FALLING
);
```

A HIGH-to-LOW transition calls the interrupt service routine:

```cpp
void joystickClicked() {
  clickPending = true;
}
```

The routine sets a `volatile` flag. The main loop processes the flag
and toggles the LEDs between enabled and disabled.

The program ignores repeated button events for 200 milliseconds after
an accepted click to reduce the effects of contact bounce.

## Uploading to the Arduino

1. Open `Joystick_LED_Controller.ino` in Arduino IDE.
2. Connect the Arduino Uno using a USB cable.
3. Select the Arduino Uno board and the correct port.
4. Click Upload.
5. Optionally open Serial Monitor at 9600 baud.

No additional libraries are required.

## Direction adjustment

If up and down work backwards, change:

```cpp
const bool REVERSE_Y = false;
```

to:

```cpp
const bool REVERSE_Y = true;
```
