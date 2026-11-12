# PixyCam

## Setting up the PixyCam

In order to use the PixyCam you will need to install [PixyMon](https://pixycam.com/downloads-pixy2/).

> NOTE: You may need to additionally install the [firmware](https://pixycam.com/downloads-pixy2/).

With the PixyMon application running, plugin the device. Your computer should automatically detect it being plugged in and you should see a window pop up.

## How to teach the PixyCam an object

This webpage contains useful information about how to configure the PixyCam to learn objects (here)[https://docs.pixycam.com/wiki/doku.php?id=wiki:v2:teach_pixy_an_object_2].

## Refer to the following image for how to wire up the PixyCam2

![image](https://docs.pixycam.com/wiki/lib/exe/fetch.php?w=640&tok=f1a03d&media=wiki:v2:image_248_2.jpg)

## UART Message Format
[Here is the link](https://docs.pixycam.com/wiki/doku.php?id=wiki:v2:porting_guide)

## XMC4700 Settings for the Pixy2
### UART Settings

#### Pins
- **Pixy Pin 6 (GND) --> XMC4700 GND**
- **Pixy Pin 2 (5V)  --> XMC4700 VDD5**
- **Pixy Pin 1 (UART Rx) --> XMC4700 6.4 (UART Tx)**
- **Pixy Pin 4 (UART Tx) --> XMC4700 6.3 (UART Rx)**

#### Device Configurator Settings
- USIC2_CH0
    - Baud: 115200
    - RX (connects to Pixy TX) = 5.1
    - TX (connects to Pixy RX) = 5.0