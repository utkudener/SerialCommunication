# 🚀 STM32 & ESP32 UART Communication Bridge

This project aims to establish an asynchronous serial communication (UART) bridge between two popular microcontrollers in the embedded systems world: **STM32 (ARM Cortex-M4)** and **ESP32 (Xtensa)**. 

In this architecture, the STM32 acts as a sensor node, processing and packaging dynamic data (temperature and counter) to transmit to the ESP32. The ESP32 acts as a listener, capturing this incoming payload and printing it to the serial terminal. In future iterations, the ESP32's Wi-Fi capabilities can be utilized to push this data to the cloud (IoT).

## 🛠️ Hardware Used
* **STM32F407VG Discovery Board** (Transmitter / TX)
* **ESP32 Development Board** (Receiver / RX)
* Jumper Wires (Mandatory for common GND connection)

## 🔌 Pin Connections (Wiring)

To ensure seamless communication with zero data loss, the hardware must be wired as follows:

| STM32F407VG Pin | Direction | ESP32 Pin | Description |
| :--- | :---: | :--- | :--- |
| **PA2 (USART2_TX)** | `--->` | **GPIO 16 (RX2)** | Data line output from the STM32. |
| **GND** | `---` | **GND** | Common ground to equalize the voltage reference between the boards. |

> ⚠️ **Hardware Note:** On the STM32F407 Discovery board, the `PA9` pin (default for USART1_TX) is hardware-tied to the USB OTG VBUS capacitor, which can cause signal distortion at high speeds. To avoid this hardware trap and maintain perfect signal integrity, the clean `PA2` (USART2) line was explicitly chosen for this project.

## ⚙️ System and Communication Configurations

To ensure both architectures speak the exact same language, the following configurations were applied identically to both devices:

* **Baud Rate:** 9600 bps *(The most stable speed against cable noise and distance)*
* **Data Bits:** 8 bit
* **Parity:** None
* **Stop Bits:** 1
* **Flow Control:** Disable
* **STM32 Clock Infrastructure:** To avoid any tolerances from the external crystal (HSE), the internal oscillator **HSI (16 MHz)** was utilized, and the system was stabilized at **84 MHz** via the PLL.

## 📈 Expected Output

When the system is running, the STM32 packages and transmits data every 2 seconds. The following logs can be observed in the ESP32 terminal with millisecond precision:

![Terminal Output](UART/UART_STM32/ExampleOfOutput.png)
