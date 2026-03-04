### Checksum
Classic subtract from 0x00 and overflow
```python
def checksum(data):
    total = 0
    for x in data:
        total += x
    total = 0x100 - (total & 0xff)
    return (total& 0xff).to_bytes()
```

## Format

```
0x1b COMMAND(1 byte) DATA(varies/optional) 0x0d CHECKSUM
```

```python
def send(data):
    data = "".join([f"{x:02x}" for x in data]).encode()
    data = b'\x1b' + data + b'\x0d'
    chk = checksum(data)
    data = data + chk
    port.write(data)
```

## Receiving
```
def rx():
    headers = {
        0x00: "Checksum error",
        0x7F: "Unknown error",
        0x7E: "Incorrect log index",
        0x7D: "Incorrect message number",
        0x7C: "Incorrect channel number",
        0x7B: "Incorrect subgroup number",
        0x7A: "End of log",
        0x79: "Start of log",
        0x78: "ID not in range",
        0x77: "Incorrect payload length",
        0x76: "Framing error",
        0x75: "Overrun",
        0x74: "CR sent without ESC",
        0x73: "Overflow",
        0x72: "Not in config",
        0x71: "Already in/out of config mode",
        0x70: "Bad flag value",
        0x6F: "Incorrect data in payload",
        0x6E: "Message during config",
        0x6D: "Incorrect data for enable/disable flag",
        0x6C: "Incorrect value for range config",
        0x6B: "Range to large",
        0x6A: "Range order is wrong",
        # 0x50: "Log entry",
        # 0x51: Vehicle Detected",
        # 0x52: "Vehicle no longer detected"
    }
    data = port.readall()
    if not data:
        return
    datas = data.strip(b'\x1b\x0d')
    for data in datas.split(b'\x1b'):
        try:
            rx_checksum = data[-1]
            if not data:
                continue
            #print(data.hex())
            header = data[0:2].decode()
            #print(bytes.fromhex(header[0:2]))
            header_value = bytes.fromhex(header[0:2])[0]
            if (header_value in headers):
                print(data[2:-2])
                print(headers[header_value])
    
            #print("["+header +"] " + data[2:-2].decode() + " / r:" + data[2:-2].hex())
            yield (header_value, data[2:-2])
        except:
            print(data.hex())
            print(traceback.print_exc())
            pass
```


## Getting codes
```python
# get 16 code entires
data = b'\x1b\x32\x36' + "00999".encode() + b'\x0d' # first digit is "band"
chk = checksum(data)
data = data + chk
port.write(data)
for codes in rx():
    print(codes)
```

## Set code
```python
# set 1 code entires
data = b'\x1b\x32\x35' + "00000f".encode() + b'\x0d' # first digit is "band", last is which group 0-f
chk = checksum(data)
data = data + chk
port.write(data)
for code1 in rx():
    print(code1)
```

## Get subgroup
```python
# get subgroup
# subgroups are 0x30 + number - so subgroup 15 = ? (question mark) ???!?!?!?
data = b'\x1b\x32\x43' + "0".encode() + b'\x0d'  
chk = checksum(data)
data = data + chk
port.write(data)
for subgroup in rx():
    print(subgroup) # returns 172
```

## Set subgroup
```python
# set subgroup
data = b'\x1b\x32\x44' + "?ff000000000000000011".encode() + b'\x0d' # subgroups are 0x30 + number - so subgroup 15 = ? (question mark) ???!?!?!?
chk = checksum(data)
data = data + chk
port.write(data)
setsubgroup=rx()
print(setsubgroup)
```

## Get /set  range
```python
send([0x2e])  # get range and flags
for r in rx():
    print(r)

# 0001 1 low
# 270F 9999 high
# 0001 1 low
# 270F 9999 high
# 11 allowunencoded?
# 11 log?

send([0x01])  # config mode
for x in rx():
    print(x)

send([0x2f ,  0xef,0x23,   0xef,0x2f,      0xef,0x23,   0xef,0x2f       , 0x11, 0x11]) 

send([0x02])  # leave config mode
for x in rx():
    print(x)

```

## Get logs
```python
send([0x13])  # log-1 log
for header, data in rx():
    record_number = int.from_bytes((bytes.fromhex(data[0:4])))
    prev_record_number = record_number
    print(f"[0x93] i:{record_number} {data.decode()[4:]}")
for x in range(551):
    send([0x12])  # log-1 log
    for header, data in rx():
        if header == 146:
            record_number = int.from_bytes((bytes.fromhex(data[0:4])))
            prev_record_number = record_number
            print(f"[0x93] i:{record_number} {data.decode()[4:]}")

```

## Get / Set intersection name
```python
send([0x08])  # intersection name
intersection_name=rx()
print(intersection_name)

# set intersection name
data = b'\x1b\x30\x35' + "meow".encode() + b'\x0d'
chk = checksum(data)
data = data + chk
port.write(data)
setint=rx()
print(setint)

```

## Get/set channel name
```python
# get channel name
data = b'\x1b\x30\x39' + "1".encode() + b'\x0d'
chk = checksum(data)
data = data + chk
port.write(data)
getch=rx()
print(getch)

# set channel name
data = b'\x1b\x30\x36' + "1woof".encode() + b'\x0d'
chk = checksum(data)
data = data + chk
port.write(data)
getch=rx()
print(getch)
```

## Get realtime status
```python
send([0x30])  # realtime status
rt=rx()
print(rt)
```