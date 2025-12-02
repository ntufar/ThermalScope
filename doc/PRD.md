# Product Requirements Document (PRD)
**Project Name:** ThermalScope
**Platform:** macOS (Native, Apple Silicon & Intel support)
**Core Value:** Real-time correlation of hardware thermal and power metrics with active processes, providing insights beyond standard OS tools.

---

## 1. Executive Summary & Problem Statement 🌡️

### 1.1. The Opportunity
Standard macOS monitoring tools like Activity Monitor only show aggregated CPU usage and a coarse thermal state (e.g., "Nominal," "Critical"). They fail to provide the granular, real-time sensor data required for detailed performance analysis, such as: individual CPU core temperatures, memory controller power draw, and fan $\text{RPM}$ tied to the exact application causing the load.

### 1.2. The Solution
**ThermalScope** will leverage low-level $\text{I/O Kit}$ and $\text{IOReport}$ APIs to create a stable, high-frequency data collector. This collector will feed a customizable, native user interface that allows developers and power users to precisely identify **thermal bottlenecks** and **power consumption spikes** caused by specific applications or background tasks.

---

## 2. User Stories & Functional Requirements

### 2.1. Data Acquisition (The Low-Level Core)
The application must establish a stable connection to the relevant system services to read data at a minimum of **2 Hz (500ms update rate)**.

| Metric Group | Required Metrics (SMC Key Examples) | API Source |
| :--- | :--- | :--- |
| **Temperature** | CPU Die (TC0C/TCXC), GPU Die (TG0D), Memory Proximity (Ts0S), Ambient (TA0P). | $\text{IOKit/AppleSMC}$ |
| **Power/Energy** | Total System Power (PSTR), CPU Package Power (PCP*), GPU Power (PCPG). | $\text{IOReport/powermetrics}$ |
| **Cooling** | Individual Fan RPM (F0Ac, F1Ac, etc.), Fan Target Speed. | $\text{IOKit/AppleSMC}$ |
| **Battery** | Charge Cycle Count (B0CT), Current Capacity, Voltage. | $\text{IOKit/IOPMPowerSource}$ |

### 2.2. Process Correlation & Telemetry
* **PID Mapping:** The background process must use $\text{mach\_task\_self}$ and $\text{libproc}$ to read active process IDs (PIDs) and memory usage.
* **Thermal Spike Attribution:** When a thermal or power metric exceeds a user-defined threshold, the application must correlate that event timestamp with the process history to attribute the event to the most resource-intensive running application at that time.

### 2.3. Visualization & Reporting
* **Real-Time Dashboard:** A primary window displaying all acquired metrics with a historical line chart view (up to 5 minutes) for analysis.
* **Menu Bar Widget:** A small, low-overhead menubar component displaying the single most critical metric (e.g., Hottest Core Temp or Total System Power).
* **Export:** Ability to export 30+ minutes of historical data (e.g., CSV/JSON) for external analysis.

---

## 3. Technical Architecture & Stack

### 3.1. Core Components
| Component | Tech Choice | Rationale |
| :--- | :--- | :--- |
| **App/UI** | **SwiftUI** | Modern, native, and efficient for creating custom charts and overlays. |
| **Data Collector Daemon** | **C++/Objective-C** | Must use low-level C APIs ($\text{IOKit}$, $\text{libproc}$) for stable, performant, and reliable access to the $\text{SMC}$ and $\text{IOReport}$ structures. |
| **IPC** | **XPC Services** | Secure, modern Apple-recommended method for Inter-Process Communication between the Swift UI and the privileged/low-level C++ daemon. |
| **Bridging** | **Swift/C++ Interoperability** | Necessary to safely translate raw $\text{SMC}$ data types (like $\text{ui16}$, $\text{sp78}$) into Swift-friendly structures and classes. |

### 3.2. Data Flow Pipeline
1.  **Daemon (C++):** An **XPC Service** runs in the background.
2.  **I/O Kit:** It calls $\text{IOServiceGetMatchingService}$ for the $\text{AppleSMC}$ or $\text{IOPowerSource}$ service.
3.  **Polling Loop:** A high-priority $\text{DispatchQueue}$ or $\text{mach}$ thread polls the $\text{SMC}$ keys and $\text{IOReport}$ channels.
4.  **IPC:** The daemon serializes the collected metrics (Temperature $\rightarrow$ Float, Power $\rightarrow$ Watt) and sends them to the main $\text{SwiftUI}$ application via the $\text{XPC}$ connection.
5.  **UI (Swift):** The app receives the metrics and updates the charts in real time.

---

## 4. Critical Engineering Challenges

### 4.1. Accessing SMC Data on Apple Silicon (M-series)
* **Challenge:** Apple has largely deprecated the direct $\text{SMC}$ temperature readout in favor of generalized **Thermal State buckets** (Nominal, Serious, Critical) on Apple Silicon. Furthermore, many classic Intel SMC keys ($\text{TC0P}$) may not exist or map to new, undocumented keys.
* **Mitigation:** The C++ daemon must first attempt to use the $\text{IOReport}$ framework to extract power and frequency data (like $\text{powermetrics}$) and use known open-source SMC key databases (like those found in $\text{asitop}$ or $\text{stats}$ projects) to map M-series specific sensor IDs.

### 4.2. Stability and I/O Kit Reference Counting
* **Challenge:** $\text{I/O Kit}$ objects are $\text{CoreFoundation}$ objects and rely on manual reference counting ($\text{IOObjectRelease}$). Mismanagement leads to memory leaks or kernel panics (though less common in user-space $\text{IOKit}$).
* **Mitigation:** The C++ code must strictly adhere to RAII principles and use $\text{CF}$ wrappers (or a dedicated $\text{C/C++}$ abstraction layer) to ensure all $\text{io\_object\_t}$ handles are properly released.

### 4.3. High-Frequency Low-Overhead Polling
* **Challenge:** Reading sensors too frequently adds unnecessary CPU overhead, defeating the purpose of diagnosing thermal load.
* **Mitigation:** The daemon's polling thread must use a precise timer (e.g., $\text{mach\_absolute\_time}$) and run at a lowered $\text{QoS}$ when idle, only escalating its priority briefly during the $\text{SMC}$ read/write cycle.
