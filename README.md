
# IoT-Based Temperature and Humidity Monitoring System

An IoT-based environmental monitoring system developed using ESP8266 NodeMCU and a DHT11 sensor. The system measures temperature and humidity, sends sensor readings to Firebase Realtime Database over Wi-Fi, and automatically logs the collected data into Google Sheets using Google Apps Script.

## 1. Project Overview

This project demonstrates how an Internet of Things (IoT) system can collect environmental data and store it on cloud platforms for monitoring and record keeping.

The ESP8266 NodeMCU acts as the main microcontroller. It reads temperature and humidity values from the DHT11 sensor and transmits the readings to Firebase Realtime Database.

Google Apps Script retrieves the latest sensor readings from Firebase and automatically appends them to a Google Sheet at regular intervals.

## 2. Features

- Real-time temperature monitoring.
- Real-time humidity monitoring.
- Wireless data transmission using ESP8266 Wi-Fi.
- Cloud data storage using Firebase Realtime Database.
- Automated data logging into Google Sheets.
- Scheduled data collection using Google Apps Script triggers.
- Periodic sensor readings and cloud updates.

## 3. Hardware Components

| Component | Purpose |
|---|---|
| ESP8266 NodeMCU | Main microcontroller and Wi-Fi connectivity |
| DHT11 Sensor | Measures temperature and humidity |
| USB Cable | Power supply and programming |
| Breadboard and Jumper Wires | Hardware connections |

## 4. Hardware Connections

The DHT11 sensor is connected to the ESP8266 NodeMCU as follows:

| DHT11 Pin | ESP8266 NodeMCU Pin |
|---|---|
| VCC | 3V3 |
| DATA | D4 |
| GND | G (GND) |

**Note:** The project currently uses the DHT11 sensor. LED indicators are planned as a future improvement and are not yet implemented.

### Circuit Connection Diagram

The following diagram illustrates the hardware connections
between the ESP8266 NodeMCU and DHT11 sensor.

![ESP8266 and DHT11 Circuit Connection Diagram](Images/circuit-diagram.png)

*Note: This is an illustrative wiring diagram, not an actual
photograph of the physical hardware setup.*

## 5. Technologies Used

### Hardware
- ESP8266 NodeMCU
- DHT11 Temperature and Humidity Sensor

### Programming
- C/C++ (Arduino)
- JavaScript (Google Apps Script)

### Development Tools
- Arduino IDE
- GitHub

### Cloud Platforms and Services
- Firebase Realtime Database
- Google Sheets
- Google Apps Script
- Wi-Fi / Internet Connectivity

## 6. System Architecture

The system follows this data flow:

```text
DHT11 Sensor
     |
     v
ESP8266 NodeMCU
     |
     v
Wi-Fi Connection
     |
     v
Firebase Realtime Database
     |
     v
Google Apps Script
     |
     v
Google Sheets
```

### Working Process

1. The DHT11 sensor measures environmental temperature and humidity.
2. The ESP8266 reads the sensor values.
3. The ESP8266 connects to a Wi-Fi network.
4. Sensor readings are transmitted to Firebase Realtime Database through an HTTPS REST API request.
5. Firebase stores the latest temperature and humidity readings.
6. Google Apps Script retrieves the sensor data from Firebase.
7. The script automatically appends the date, time, temperature, and humidity to Google Sheets.
8. A time-driven trigger executes the script every five minutes.

## 7. Firebase Realtime Database

Firebase Realtime Database is used as the cloud storage platform for sensor readings.

The ESP8266 sends data to the following database path:

```text
/sensor
```

Example database structure:

```json
{
  "sensor": {
    "temperature": 31.4,
    "humidity": 60
  }
}
```

The ESP8266 updates this data periodically using an HTTP PUT request.

**Important:** The current implementation overwrites the latest sensor readings rather than maintaining a historical record in Firebase. Historical records are collected in Google Sheets.

## 8. Google Sheets Integration

Google Apps Script connects Firebase Realtime Database with Google Sheets.

The script:
- Fetches the latest sensor readings from Firebase.
- Extracts temperature and humidity values.
- Adds the current date and time.
- Appends the readings as a new row in Google Sheets.

Example spreadsheet structure:

| Date & Time | Temperature (°C) | Humidity (%) |
|---|---:|---:|
| Example timestamp | 31.4 | 60 |
| Example timestamp | 31.3 | 58 |

A time-driven trigger is configured to execute the `getSensorData()` function every five minutes.

## 9. Project Setup

### Requirements

Before starting, install or create the following:

- Arduino IDE
- ESP8266 board support package
- Adafruit DHT sensor library
- Adafruit Unified Sensor library
- Firebase project with Realtime Database
- Google account for Google Sheets and Apps Script

### Step 1: Configure Arduino IDE

1. Install Arduino IDE.
2. Add ESP8266 board support.
3. Select **NodeMCU 1.0 (ESP-12E Module)**.
4. Install the Adafruit DHT sensor library.
5. Install Adafruit Unified Sensor library.
6. Connect the ESP8266 using USB.

### Step 2: Configure Firebase

1. Create a Firebase project.
2. Open Realtime Database.
3. Create a database.
4. Copy the database URL.
5. Configure appropriate database security rules before deployment.

### Step 3: Configure Arduino Code

Open:

`Arduino/ESP8266_Temperature_Firebase.ino`

Update the following placeholders:

```cpp
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";
const char* firebaseURL = "YOUR_FIREBASE_DATABASE_URL";
```

Use your own Wi-Fi credentials and Firebase database URL.

### Step 4: Upload Arduino Code

1. Select the correct ESP8266 board.
2. Select the correct COM port.
3. Upload the code.
4. Open Serial Monitor at 115200 baud.
5. Verify Wi-Fi connection and sensor readings.
6. Check Firebase Realtime Database for updated values.

### Step 5: Configure Google Sheets

1. Create a Google Sheet.
2. Add these column headings:
   - Date & Time
   - Temperature (°C)
   - Humidity (%)
3. Open Extensions → Apps Script.
4. Copy the code from `Google-Apps-Script/Code.gs`.
5. Replace the Firebase URL placeholder with your own database URL.
6. Save and authorize the script.

### Step 6: Configure Automatic Data Logging

1. Open Apps Script.
2. Select Triggers.
3. Add a trigger for `getSensorData`.
4. Select Time-driven as the event source.
5. Select Minutes timer.
6. Choose Every 5 minutes.
7. Save the trigger.

The script will now periodically retrieve the latest readings from Firebase and append them to Google Sheets.

## 10. Testing and Results

The system was tested using an ESP8266 NodeMCU connected to a DHT11 sensor.

The following operations were successfully verified:

- DHT11 successfully measured temperature and humidity.
- ESP8266 successfully connected to Wi-Fi.
- Sensor readings were transmitted to Firebase.
- Firebase returned HTTP response code 200.
- Temperature and humidity values appeared in Firebase Realtime Database.
- Google Apps Script successfully retrieved Firebase data.
- Sensor readings were automatically appended to Google Sheets.
- Time-driven trigger successfully executed at five-minute intervals.

Example observed readings:

| Parameter | Example Reading |
|---|---:|
| Temperature | 31.4 °C |
| Humidity | 60% |
| Firebase HTTP Response | 200 |
| Google Sheets Logging Interval | 5 minutes |

*These are example readings observed during testing, not fixed sensor values.*

## 11. Limitations

- DHT11 provides basic temperature and humidity measurements.
- Firebase currently stores only the latest sensor reading.
- Historical readings are maintained in Google Sheets.
- Data collection depends on the ESP8266 being powered and connected to Wi-Fi.
- Google Sheets logging depends on the Apps Script trigger and successful Firebase access.
- The current demonstration code uses `client.setInsecure()`, which disables TLS certificate verification.

## 12. Future Improvements

- Add green and red LED indicators for status alerts.
- Implement secure Firebase database rules and authentication.
- Add a web-based monitoring dashboard.
- Introduce temperature and humidity threshold alerts.
- Store historical readings directly in Firebase.
- Generate graphs and reports from collected sensor data.
- Improve HTTPS certificate validation.

## 13. Repository Structure

```text
ESP8266-IoT-Temperature-Monitoring/
│
├── Arduino/
│   └── ESP8266_Temperature_Firebase.ino
│
├── Google-Apps-Script/
│   └── Code.gs
│
├── Images/
│   ├── circuit.jpg
│   ├── firebase-dashboard.png
│   └── google-sheets.png
│
└── README.md
```

## 14. Learning Outcomes

Through this project, I gained practical experience in:

- Microcontroller programming using ESP8266.
- Interfacing sensors with embedded systems.
- Wireless communication using Wi-Fi.
- Cloud database integration using Firebase.
- Working with REST APIs and HTTPS requests.
- Automating cloud data collection using Google Apps Script.
- Storing and organizing IoT sensor data in Google Sheets.

## 15. Author

**Waniya Sami**

BS Computer Science

GitHub: [WaniyaSami](https://github.com/WaniyaSami)

---

If you find this project useful, feel free to explore the repository.
