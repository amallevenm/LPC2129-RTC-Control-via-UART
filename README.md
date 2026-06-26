#  LPC2129 RTC Control via UART (CLI-Based)


This project demonstrates how to build a **command-line style interface (CLI)** over UART to interact with hardware peripherals like the RTC.

---

## Features

* Real-Time Clock (RTC) initialization and management
* UART0-based command interface (HyperTerminal / Serial Monitor)
* Supports command-based interaction:

  * `GET` → Read current RTC date & time
  * `SET` → Update RTC using formatted string
* Automatic time display every minute using RTC interrupt

---

## System Overview

```
PC (Terminal)
     ⇅ UART0
LPC2129 MCU
     ⇅
   RTC Module (internal)
```

---

## Hardware Requirements

* LPC2129 Development Board
* USB to Serial Converter (or onboard UART interface)
* PC with serial terminal (HyperTerminal, PuTTY, Tera Term, etc.)

---


## UART Configuration

* Baud Rate: 9600
* Data Bits: 8
* Stop Bits: 1
* Parity: None

---

## How It Works

### 1. Command Handling

The system listens continuously on UART0.
When a command is received, it is processed after detecting `\r` or `\n`.

---

### 2. Supported Commands

#### GET

Displays current RTC time and date.

```
GET
```

Output:

```
time: 18:04:48
date: 21/04/2026
```

---

#### SET

Used to update RTC time and date.

```
SET
```

Then provide input in this exact format:

```
Tue Apr 21 18:04:48 2026
```
 Format:

```
<DAY> <MONTH> <DATE> <HH:MM:SS> <YEAR>
```

Example:

```
Mon Aug 15 10:30:45 2026
```

---

#### Invalid Command

Any unsupported command will return:

```
wrong command
```

---

##  RTC Interrupt Feature

* RTC generates an interrupt **every minute**
* ISR sets a flag
* Main loop prints updated time/date via UART



---

## Project Structure

```
├── main.c            # Main application logic
├── uart.c / uart.h  # UART configuration & ISR
├── rtc.c / rtc.h    # RTC setup and utilities
```

*(structure may vary based on your setup)*

---

## Key Concepts Demonstrated

* Interrupt-driven UART communication
* RTC configuration 
* String parsing in embedded systems
* Command-line interface design (embedded CLI)

---

##  Notes

* Input format for `SET` must match exactly (case-sensitive)
* Designed for learning and prototyping embedded systems

---

## Author

**Amal Leven**
