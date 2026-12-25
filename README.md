# Telemetry and Sensor Monitoring Simulator

[English](#telemetry-and-sensor-monitoring-simulator) | [Türkçe](#türkçe)

A C++17 console application that simulates sensor measurements, validates data, and records results in CSV format.

## Features

- Simulates temperature, speed, and altitude sensors.
- Generates random changes in sensor measurements.
- Validates sensor values against minimum and maximum limits.
- Rejects invalid sensor configurations using exceptions.
- Handles CSV file opening failures.
- Records measurements and validation statuses in CSV format.
- Configures the step count and sensor limits through `config.txt`.
- Includes automated tests for data validation, configuration loading, and CSV logging.

## Technologies

- C++17
- Object-Oriented Programming (OOP)
- Standard Template Library (STL)
- CMake
- CTest
- GCC / MinGW

## Project Structure

```text
telemetry-simulator/
|-- include/
|   |-- Config.h
|   |-- Sensor.h
|   |-- DataValidator.h
|   |-- DataLogger.h
|-- src/
|   |-- main.cpp
|   |-- Config.cpp
|   |-- Sensor.cpp
|   |-- DataValidator.cpp
|   |-- DataLogger.cpp
|-- tests/
|   |-- test_config.cpp
|   |-- test_validator.cpp
|   |-- test_logger.cpp
|-- data/
|   |-- telemetry.csv
|-- config.txt
|-- CMakeLists.txt
|-- README.md
|-- .gitignore
```

## Configuration

The `config.txt` file controls the number of simulation steps and the sensor limits.

```text
simulation_steps=8

# Sensor limits
temperature.min=-40
temperature.max=125
speed.min=0
speed.max=300
altitude.min=0
altitude.max=10000
```

Missing keys use the default values shown above, except `simulation_steps`, which defaults to 5. Unknown keys and invalid values stop the program with an error. Each sensor's starting value (24.5, 80, 120) must be within its limits.

## Build

Configure the project:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

The shared sources are compiled once into the `telemetry_core` library, which the application and the tests link against.

Build the application and tests:

```powershell
cmake --build build
```

## Run

Run the application from the project root directory:

```powershell
.\build\telemetry.exe
```

The application reads `config.txt` and writes measurements and validation statuses to `data/telemetry.csv`. The CSV output may change each time the simulation runs.

At the end, a validation demo prints a test sensor's reading twice: first within its limits (`VALID`), then above them (`INVALID`). The demo is not written to the CSV file.

The application reports an error if the configuration file is missing or invalid, or if the CSV file cannot be opened.

## Run Tests

Run all registered tests:

```powershell
ctest --test-dir build --output-on-failure
```

The tests cover normal values, boundary conditions, values outside the limits, invalid sensor configurations, configuration loading and rejected input, CSV headers, and measurement formatting.

## Future Improvements

These are not implemented yet:

- Append timestamped records to the CSV file instead of overwriting it on every run.
- Run the tests automatically with GitHub Actions.

## Project Purpose

This project was developed to practice C++ object-oriented programming, encapsulation, separation of responsibilities, data validation, exception handling, file handling, automated testing, and build configuration.

---

## Türkçe

Sensör ölçümlerini simüle eden, verileri doğrulayan ve sonuçları CSV biçiminde kaydeden bir C++17 konsol uygulaması.

### Özellikler

- Sıcaklık, hız ve irtifa sensörlerini simüle eder.
- Sensör ölçümlerinde rastgele değişimler üretir.
- Sensör değerlerini alt ve üst sınırlara göre doğrular.
- Geçersiz sensör ayarlarını exception (istisna) ile reddeder.
- CSV dosyasının açılamaması durumunu ele alır.
- Ölçümleri ve doğrulama durumlarını CSV biçiminde kaydeder.
- Adım sayısı ve sensör sınırları `config.txt` ile ayarlanır.
- Veri doğrulama, ayar okuma ve CSV kaydı için otomatik testler içerir.

### Teknolojiler

- C++17
- Nesne Yönelimli Programlama (OOP)
- Standart Şablon Kütüphanesi (STL)
- CMake
- CTest
- GCC / MinGW

### Proje Yapısı

```text
telemetry-simulator/
|-- include/
|   |-- Config.h
|   |-- Sensor.h
|   |-- DataValidator.h
|   |-- DataLogger.h
|-- src/
|   |-- main.cpp
|   |-- Config.cpp
|   |-- Sensor.cpp
|   |-- DataValidator.cpp
|   |-- DataLogger.cpp
|-- tests/
|   |-- test_config.cpp
|   |-- test_validator.cpp
|   |-- test_logger.cpp
|-- data/
|   |-- telemetry.csv
|-- config.txt
|-- CMakeLists.txt
|-- README.md
|-- .gitignore
```

### Yapılandırma

`config.txt` dosyası simülasyon adım sayısını ve sensör sınırlarını belirler.

```text
simulation_steps=8

# Sensor limits
temperature.min=-40
temperature.max=125
speed.min=0
speed.max=300
altitude.min=0
altitude.max=10000
```

Dosyada olmayan anahtarlar için yukarıda gösterilen varsayılan değerler kullanılır; yalnızca `simulation_steps` varsayılan olarak 5'tir. Bilinmeyen anahtarlar ve geçersiz değerler programı hata mesajıyla durdurur. Her sensörün başlangıç değeri (24.5, 80, 120) kendi sınırları içinde olmalıdır.

### Derleme

Projeyi yapılandırın:

```powershell
cmake -S . -B build -G "MinGW Makefiles"
```

Ortak kaynaklar bir kez derlenerek `telemetry_core` kütüphanesine toplanır; uygulama ve testler bu kütüphaneyi kullanır.

Uygulamayı ve testleri derleyin:

```powershell
cmake --build build
```

### Çalıştırma

Uygulamayı proje kök dizininden çalıştırın:

```powershell
.\build\telemetry.exe
```

Uygulama `config.txt` dosyasını okur; ölçümleri ve doğrulama durumlarını `data/telemetry.csv` dosyasına yazar. CSV çıktısı her çalıştırmada değişebilir.

Programın sonunda bir doğrulama demosu, test sensörünün değerini iki kez yazdırır: önce sınırların içinde (`VALID`), sonra üst sınırın üzerinde (`INVALID`). Demo CSV dosyasına yazılmaz.

Ayar dosyası eksik veya geçersizse ya da CSV dosyası açılamazsa uygulama hata bildirir.

### Testleri Çalıştırma

Kayıtlı tüm testleri çalıştırın:

```powershell
ctest --test-dir build --output-on-failure
```

Testler normal değerleri, sınır koşullarını, sınır dışı değerleri, geçersiz sensör ayarlarını, ayar okumayı ve reddedilen girdileri, CSV başlıklarını ve ölçüm biçimlendirmesini kapsar.

### İleride Yapılabilecekler

Bunlar henüz uygulanmadı:

- Her çalıştırmada CSV dosyasının üzerine yazmak yerine zaman damgalı kayıtlar eklemek.
- Testleri GitHub Actions ile otomatik çalıştırmak.

### Projenin Amacı

Bu proje; C++ nesne yönelimli programlama, kapsülleme, sorumlulukların ayrılması, veri doğrulama, istisna yönetimi, dosya işlemleri, otomatik test ve derleme yapılandırması konularında pratik yapmak için geliştirilmiştir.
