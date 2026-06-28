# STM32L452 Internal Thermal Sensing

A lightweight firmware application for the **STM32L452** (Nucleo-L452RE) microcontroller that reads the internal CPU temperature sensor using the ADC and transmits the data over UART via a non-blocking, interrupt-driven architecture.

## 🚀 Features

- **Non-Blocking UART Communication**: Uses hardware interrupts (`HAL_UART_RxCpltCallback`) paired with a custom **Ring Buffer** to prevent data loss.
- **Efficient Task Delegation**: Timer interrupts trigger a safe processing flag, moving heavy string formatting (`snprintf`) and data transmission into the main application thread.
- **Precise 1-Second Sampling**: Tailored hardware timer configurations adapted for the 4 MHz internal MSI clock.

---

## 🛠️ Hardware & Peripherals Configuration

### 1. Clock Configuration (SystemClock_Config)
- **Source**: MSI Oscillator (Range 6)
- **Core Clock Speed**: 4 MHz

### 2. TIM2 (1-Second Interrupt Generator)
- **Prescaler**: `4000 - 1` (Down-divides 4 MHz to 1 kHz)
- **Period**: `1000 - 1` (Counts 1000 steps to create exactly 1.0s delay)
- **NVIC**: TIM2 global interrupt **Enabled**

### 3. ADC1 (Internal Temperature Sensor)
- **Channel**: Temperature Sensor Channel
- **Resolution**: 12-bit (Required for factory calibration matching)
- **Scan/Continuous Modes**: Managed via single-channel software polling
- **Sampling Time**: `247.5 Cycles` or higher (Crucial for charging the internal sensor capacitor properly)

### 4. USART2 (CLI Communication)
- **Baud Rate**: 115200
- **Word Length**: 8 Bits
- **Stop Bits**: 1
- **Parity**: None
- **NVIC**: USART2 global interrupt **Enabled**

---

## 💻 Code Architecture Overview

### Data Flow Layout
```text
[Hardware Interrupts]
  ├── TIM2 Elapsed Interrupt ──> Set `timer_ready_flag = 1`
  └── USART2 Rx Interrupt     ──> Push character to Ring Buffer ──> Re-arm IT Rx
           │
[Main Loop Thread (while 1)]
  ├── Timer_Process()   ──> Checks flag ──> Reads ADC ──> Formats & Sends via UART
  └── UART_Process()    ──> Pops Ring Buffer ──> Builds string ──> Executes command
```

---

## 📟 How to Use (CLI Interface)

1. Connect the STM32L452 Nucleo board to your PC via Mini-USB.
2. Open a serial terminal wrapper (e.g., PuTTY, Tera Term) with the following parameters:
   - **Baud Rate**: 115200
   - **Data Bits**: 8
   - **Parity**: None
   - **Stop Bits**: 1
3. **Automated Readout**: The device will automatically stream the internal temperature every 1 second:
   ```text
   [Timer]: Current Temp is 28.00 C
   [Timer]: Current Temp is 28.00 C
   ```
4. **Manual Command Query**: Type `temperature` and press **Enter** (`\r` or `\n`) to fetch an instantaneous on-demand measurement:
   ```text
   [Nucleo]:Temperature is 28.00 C
   ```

---

## 📝 Factory Calibration Technical Context

The firmware utilizes the factory-burned calibration parameters located within the system memory area of the STM32L452 structure to translate raw 12-bit ADC data into precise Celsius values:
- **`TS_CAL1_ADDR`** (`0x1FFF75A8`): Sensor value acquired at 30 °C.
- **`TS_CAL2_ADDR`** (`0x1FFF75CA`): Sensor value acquired at 130 °C.