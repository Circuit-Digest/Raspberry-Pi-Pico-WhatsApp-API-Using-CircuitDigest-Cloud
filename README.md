# Raspberry Pi Pico W WhatsApp Alert System

<div align="center">
  <img src="Images/Sending-WhatsApp-Alert-Using-Raspberry-Pi-Pico.png" alt="Sending WhatsApp Alert Using Raspberry Pi Pico" width="600"/>
</div>

Send real-time WhatsApp notifications from your Raspberry Pi Pico W using the CircuitDigest Cloud WhatsApp API. Monitor sensors, detect rain, and receive instant alerts directly to your smartphone without manual intervention.

## Table of Contents
- [Introduction](#introduction)
- [Components Required](#components-required)
- [Circuit Diagram](#circuit-diagram)
- [Hardware Setup](#hardware-setup)
- [CircuitDigest Cloud Setup](#circuitdigest-cloud-setup)
- [Understanding Templates & Payload Structure](#understanding-templates--payload-structure)
- [Firmware Working & Code Explanation](#firmware-working--code-explanation)
- [Uploading the Code](#uploading-the-code)
- [Implementation Results](#implementation-results)
- [License](#license)
- [Contact](#contact)

## Introduction

This project demonstrates how to build an automated rain detection system using **Raspberry Pi Pico W** that sends WhatsApp alerts when rain is detected. The system connects to WiFi, monitors a rain sensor continuously, and communicates with the CircuitDigest Cloud platform to deliver formatted WhatsApp messages to your phone.

**Key Features:**
- Real-time rain detection with instant WhatsApp notifications
- Secure HTTPS communication with CircuitDigest Cloud
- Customizable alert templates
- Cooldown mechanism to prevent message flooding
- Easy to adapt for other sensors (temperature, motion, etc.)

## Components Required

<div align="center">
  <img src="Images/WhatsApp-API-Raspberry-Pi-Pico-Components-Used.png" alt="Components Used" width="600"/>
</div>

| Component | Description |
|-----------|-------------|
| Raspberry Pi Pico W | WiFi-enabled microcontroller |
| Rain Sensor Module | Digital rain/moisture detection sensor |
| Breadboard | For prototyping connections |
| Jumper Wires | Male-to-male and male-to-female |
| Micro USB Cable | For power and programming |

## Circuit Diagram

<div align="center">
  <img src="Images/WhatsApp-API-Raspberry-Pi-Pico-Circuit-Diagram.png" alt="Circuit Diagram" width="600"/>
</div>

**Connections:**
- Rain Sensor VCC → Pico W 3.3V (Pin 36)
- Rain Sensor GND → Pico W GND (Pin 38)
- Rain Sensor D0 (Digital Output) → Pico W GP15 (Pin 20)

## Hardware Setup

<div align="center">
  <img src="Images/WhatsApp-API-Raspberry-Pi-Pico-Hardware-Image.png" alt="Hardware Setup" width="600"/>
</div>

1. Connect the rain sensor module to the Raspberry Pi Pico W as per the circuit diagram
2. Ensure all ground connections are common
3. Power the Pico W via Micro USB cable
4. Verify the rain sensor LED indicator is functioning

## CircuitDigest Cloud Setup

The CircuitDigest Cloud platform provides a simple API for sending WhatsApp messages. Follow these steps to set up your account and get your API credentials.

### Step 1: Create an Account

<div align="center">
  <img src="Images/cd-cloud-login-page.png" alt="CircuitDigest Cloud Login" width="500"/>
</div>

Visit [CircuitDigest Cloud](https://cloud.circuitdigest.com) and create a free account.

### Step 2: Access WhatsApp Notification API

<div align="center">
  <img src="Images/whatsapp-notification-api.png" alt="WhatsApp Notification API" width="500"/>
</div>

Navigate to the WhatsApp Notification API section from the dashboard.

### Step 3: Link Your Phone Number

<div align="center">
  <img src="Images/link-phone-number.png" alt="Link Phone Number" width="500"/>
</div>

Enter your WhatsApp-registered phone number (with country code) to receive alerts.

<div align="center">
  <img src="Images/linked-phone-number.png" alt="Linked Phone Number" width="500"/>
</div>

Verify that your number is successfully linked.

### Step 4: Get Your API Key

<div align="center">
  <img src="Images/select-api-keys icon.png" alt="API Keys" width="500"/>
</div>

Copy your unique API key from the dashboard. This key authenticates all requests from your Raspberry Pi Pico W.

### Step 5: Check Usage Limits

<div align="center">
  <img src="Images/api-usage-limits.png" alt="API Usage Limits" width="500"/>
</div>

Review your API usage limits and available message quota.

## Understanding Templates & Payload Structure

Every WhatsApp message sent from your Raspberry Pi Pico W WhatsApp notification system follows the same HTTPS request format. You do not need separate functions for each template. You only change two things: the `template_id` and the values inside the `variables` object. Everything else remains identical. This approach keeps the firmware simple, reduces bugs, and makes the code reusable across different sensors and projects.

Think of the payload as a container. The structure stays fixed, while the data changes dynamically based on your sensor readings. For example, one project may send rain status, while another sends temperature values or motion detection. The CircuitDigest Cloud platform reads your JSON, inserts the variable values into the selected template, and delivers the final WhatsApp message automatically.

### Standard JSON Format

Use this structure for all templates. Do not modify the field names.

```json
{
  "phone_number": "+919876543210", //Replace with registered number
  "template_id": "template_001",
  "variables": {
    "device_name": "Rain Sensor",
    "var1": "Rain Detected",
    "var2": "Active",
    "var3": "Location XYZ"
  }
}
```

### Field Explanation

| Field | Description |
|-------|-------------|
| `phone_number` | Recipient WhatsApp number with country code |
| `template_id` | Selects which message format to use |
| `variables` | Dynamic values inserted into the template |
| `device_name` / `var1` / `var2` / `var3` / `var4` | Any sensor data or text you want to send |

You can rename variables based on the template requirements, such as `event_type`, `status`, or `location`. The platform maps them automatically.

### How It Works Internally

The Pico W sends this JSON through an HTTPS POST request. CircuitDigest Cloud receives the request, validates your API key, reads the `template_id`, and loads the corresponding WhatsApp template. The system then replaces each `{#var#}` placeholder with the values you provided and sends the final formatted message to the user.

You do not build the message text manually. The template handles formatting. Your firmware only supplies data.

### Example Payloads (Reference Only)

These examples demonstrate format only. Replace all values with your real sensor data.

**Rain Detection Alert:**
```json
{
  "phone_number": "+919876543210", //Replace with registered number
  "template_id": "rain_alert",
  "variables": {
    "device_name": "Rain Sensor Module",
    "event_type": "Rain Detection",
    "status": "Rain Detected",
    "location": "Backyard"
  }
}
```

**System Status Update:**
```json
{
  "phone_number": "+919876543210", //Replace with registered number
  "template_id": "status_update",
  "variables": {
    "device_name": "Weather Station",
    "status": "Operational",
    "var1": "Monitoring Active"
  }
}
```

**Maintenance or Service Reminder:**
```json
{
  "phone_number": "+919876543210", //Replace with registered number
  "template_id": "maintenance_alert",
  "variables": {
    "device_name": "Rain Sensor",
    "message": "Sensor cleaning required"
  }
}
```

> **Important:** Treat the examples only as a guide to understand the format. Do not copy the values as they are. Replace them with your own sensor readings or device data. You can send rain status, moisture level, sensor state, or any other value that your project generates. The system simply places whatever you send into the selected template.

## Firmware Working & Code Explanation

Before diving into the complete sketch, understand the overall logic of the program. The Raspberry Pi Pico W connects to a WiFi network, reads the digital signal from the rain sensor, and checks whether rain has been detected. When the sensor detects moisture, the device sends a WhatsApp alert through CircuitDigest Cloud using a secure HTTPS request. The program then waits for a short cooldown period to avoid repeated alerts and continues monitoring the sensor.

### Library Includes

The sketch starts by loading the required libraries. These libraries handle WiFi communication and secure HTTPS requests.

```cpp
#include <WiFi.h>
#include <WiFiClientSecure.h>
```

- `WiFi.h` manages internet connectivity
- `WiFiClientSecure.h` enables HTTPS communication with the cloud server for secure message transmission

### Pin and Configuration Definitions

```cpp
#define RAIN_SENSOR_PIN 15
#define COOLDOWN_PERIOD 60000 // 60 seconds
```

The code defines the GPIO pin for the rain sensor. Using macros makes the program easier to modify later and avoids hardcoding values throughout the sketch. The cooldown value prevents message flooding. Without this delay, the Pico W would send alerts continuously while the rain continues.

### WiFi and API Credentials

```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* apiKey = "YOUR_API_KEY";
const char* phoneNumber = "+919876543210";
```

WiFi credentials and API details come next. These values allow the board to connect to the internet and authenticate requests with the WhatsApp API.

### Setup Function

The `setup()` function runs only once when the board powers on. It starts serial communication for debugging, configures the sensor pin as input, and connects the Pico W to WiFi. The program waits until the connection succeeds before moving forward, which ensures that alerts never fail due to a missing internet connection.

### Main Loop

Inside the main loop, the Pico W reads the digital signal from the rain sensor repeatedly. This continuous reading allows the device to respond immediately when rain is detected.

The program then checks whether rain has been detected. The sensor output is LOW when moisture is present. If the condition becomes true and the cooldown period has passed, the device prepares to send an alert.

### WhatsApp Sending Function

When triggered, the firmware calls the WhatsApp sending function. This function handles the entire API communication process:

1. The Pico W first connects securely to the CircuitDigest Cloud server
2. The code builds the JSON payload with phone number, template ID, and dynamic sensor status
3. The program sends the HTTP headers followed by the JSON body
4. After sending the request, the client waits for the server's response and closes the connection
5. Finally, the firmware stores the current time to restart the cooldown timer

In short, the entire workflow stays simple and reliable. The Pico W reads the sensor, checks the condition, sends a message only when necessary, and repeats the cycle. This clean structure keeps the project easy to understand, easy to maintain, and suitable for any other sensor or alert type.

## Uploading the Code

Install the required tools and upload the firmware to the Raspberry Pi Pico W before testing the alert system. These steps prepare the board, flash the program, and verify that everything works correctly.

### Steps

1. **Install required board support:** Open Arduino IDE and install the Raspberry Pi Pico/RP2040 board package from Boards Manager. Search for "Raspberry Pi Pico" and install the official package by Earle F. Philhower, III.

2. **Configure the project:** Connect the Pico W using a Micro USB cable while holding the BOOTSEL button, open the sketch, and update your WiFi name, password, API key, and recipient phone number inside the code.

3. **Select the board and upload:** Choose "Raspberry Pi Pico W" from Tools → Board, select the correct Port, and click Upload to compile and flash the firmware into the board.

4. **Verify operation:** Open Serial Monitor (115200 baud) to confirm WiFi connection. Test the rain sensor by applying water to the detection pad and check that the WhatsApp alert is delivered automatically.

## Implementation Results

After uploading the firmware and powering the Raspberry Pi Pico W, the Raspberry Pi Pico W WhatsApp alert system starts connecting to WiFi and begins monitoring the rain sensor continuously. You can observe the live sensor status and connection details in the Serial Monitor. When moisture is detected on the sensor pad, the Pico W immediately prepares the payload and sends a secure request to CircuitDigest Cloud, which then delivers the WhatsApp alert to the registered phone number.

In the demonstration, you can see water being applied to the rain sensor and the alert triggering as soon as moisture is detected. The Raspberry Pi Pico W notification appears instantly on WhatsApp with the device name, event type, status, and location details. After sending one alert, the system waits for the cooldown period and then continues monitoring without spamming messages.

## License

This project is licensed under the **MIT License**.



## Contact

For questions, support, or collaboration opportunities:

- **Website:** [CircuitDigest](https://www.circuitdigest.com)
- **Cloud Platform:** [CircuitDigest Cloud](https://circuitdigest.cloud)