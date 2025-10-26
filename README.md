# About this repo

This repo contains an attempt to write C code for running the [SGP40 VOC sensor](https://www.waveshare.com/wiki/SGP40_VOC_Sensor#Documents) on a `Raspberry Pi Pico 2`. The example code provided by Waveshare does not include a Pico variant.

## Roadmap

- [x] `Hello world` that is read using USB
- [ ] `Hello world` that is read using WiFi
- [ ] Connect to the `SGP40 VOC Sensor` and read data using WiFi

## How to build

:warning: This repo does not contain all dependencies needed to compile for the Raspberry Pi Pico :warning:

This is the recommended layout for a pico project and this repo does not include the `pico-sdk` and `picotool` directories:

```
|-- pico-sdk
|-- picotool
|-- my_project/
  │── CMakeLists.txt        # Main CMake configuration
  │── main.cpp              # Your main C++ code
  │── include/              # (Optional) Header files
  │── src/                  # (Optional) Other source files
  │── build/                # (Generated build files go here)
```

### Dependencies

- CMAKE
- Pico SDK
  - `gcc-arm-none-eabi` - cross-compiler to compile for the `RP2350` chip

#### Installing the Pico SDK

Unzipping `pico-sdk-2.1.1.tar.gz` will not work if it's a pico w board and you wish to use any wireless feature. The pico git repository uses git modules and the tar file does not include the repositories of the submodules. Instead, `git clone` the [Raspberry Pi Pico SDK repository](https://github.com/raspberrypi/pico-sdk.git) and then run `git submodule update --init`. This will clone code into the `lib` directory.


### Let's build

```sh
mkdir build
cd build
cmake -DPICO_BOARD=pico2_w -DPICO_SDK_PATH=../../pico-sdk .. # Assumes the project layout shown above
make -j4
```

The compiled binaries show up in the `build` directory. Plug in the Pico board while holding the BOOTSEL button to make it appear as a USB storage device. Then copy the UF2 file to the Pico:

```sh
cp airmon.uf2 /media/{username}/RP2350 # The name airmon is set in the add_executable() call in the CMakeLists.txt file
```

This will flash the UF2 file to the Pico board which will then restart. There are several CLI tools that can be used to read the output via USB but the simplest option is:

```sh
cat /dev/ttyACM0
```

:bulb: Bonus information for enquring minds:

- The `/dev` directory is a virtual directory with files that represent hardware **devices** ("everything is a file")
- `tty` stands for `teletype` and is used for `character devices` that send/receive bytes in a stream (serial ports, keyboards)
- The `ACM` (Abstract Control Model) part comes from the driver type that is used by microcontrollers that inplement the USB CDC ACM serial class (driver: cdc_acm)
- Use `udevadm info -a -n /dev/ttyACM0` to get more info about a device
