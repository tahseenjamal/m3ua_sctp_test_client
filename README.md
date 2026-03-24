# M3UA SCTP Test Client (TCAP Router Tester)

This is a minimal C-based SCTP client that sends **M3UA DATA messages** (with SCCP + TCAP payload) to a TCAP Router.

It is useful for:
- Testing M3UA ingestion on your TCAP router
- Validating SCCP + TCAP parsing
- Verifying PPID handling (critical for SIGTRAN)

---

## 🧠 What This Program Does

- Opens an SCTP connection to a TCAP Router
- Sends valid **M3UA DATA (Class=TRANSFER, Type=DATA)** messages
- Uses correct:
  - **PPID = 3 (M3UA)** ✅
  - Routing Context
  - Protocol Data (OPC/DPC/SI/NI/MP)
- Embeds a sample:
  - SCCP UDT
  - TCAP BEGIN (with OTID)

---

## 📦 Prerequisites (Ubuntu)

Install required libraries:

```bash
sudo apt update
sudo apt install -y gcc libsctp-dev lksctp-tools
````

Verify SCTP kernel module:

```bash
lsmod | grep sctp || sudo modprobe sctp
```

---

## 🏗 Build

```bash
make
```

This will generate:

```
m3ua_client
```

---

## 🚀 Run

```bash
./m3ua_client
```

Expected output:

```
Connected to TCAP router
Sent M3UA DATA
Sent M3UA DATA
...
```

---

## ⚙️ Configuration

Edit in `main.c`:

### Router IP

```c
inet_pton(AF_INET, "192.168.1.66", &addr.sin_addr);
```

### Router Port

```c
addr.sin_port = htons(2906);
```

---

## 📡 Packet Structure

### M3UA Header

* Version: 1
* Class: 1 (TRANSFER)
* Type: 1 (DATA)

### Parameters Included

* Routing Context (0x0006)
* Protocol Data (0x0210)

### Protocol Data Fields

| Field | Value    |
| ----- | -------- |
| OPC   | 1        |
| DPC   | 2        |
| SI    | 3 (SCCP) |
| NI    | 2        |
| MP    | 0        |

---

## ⚠️ Critical Detail

### PPID MUST be 3

```c
sinfo->sinfo_ppid = htonl(3);
```

If PPID is incorrect:

* osmo-stp will ignore packets
* router will not parse messages

---

## 🧪 Testing Tips

### 1. Check if Router is Listening

```bash
ss -lnp | grep 2906
```

Expected:

```
sctp LISTEN 0 1024 0.0.0.0:2906
```

---

### 2. Capture Traffic (Optional)

```bash
sudo tcpdump -i any port 2906 -X
```

---

### 3. Debug Router Logs

You should see:

* M3UA DATA received
* SCCP parsed
* TCAP BEGIN detected
* OTID extracted

---

## 🔁 Behavior

* Sends 5 M3UA DATA messages (1 per second)
* Keeps connection alive indefinitely

---

## 🧱 File Structure

```
.
├── main.c
├── Makefile
└── README.md
```

---

## 🔧 Future Enhancements

* Add ASPUP / ASPAC handshake
* Support multiple streams
* Add configurable OPC/DPC
* TCAP CONTINUE / END generation
* Load testing (TPS benchmarking)

---

## 💻 Use Case

Designed for:

* TCAP Router validation
* SIGTRAN testing lab
* Pre-production telecom integration

---

## ⚡ Notes

* This is **not a full M3UA stack**
* No state machine (ASPUP/ASPAC)
* Pure DATA sender for fast validation

---

## 📜 License

MIT (or your choice)

````

