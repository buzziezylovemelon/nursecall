# Smart Nurse Call

โปรแกรม Windows สำหรับผู้ป่วยที่ใช้มือไม่สะดวก ขยับเมาส์ด้วยการหันหน้า คลิกด้วยการหลับตา และส่งข้อความขอความช่วยเหลือเข้า LINE

เขียนด้วย C++/CLI (Windows Forms) และ OpenCV

## ทำอะไรได้

**ควบคุมเมาส์ (หน้าต่าง NeuroCursor)**
- หาใบหน้าจากเว็บแคมด้วย Haar Cascade
- กด "จับภาพหน้าตรง" เพื่อตั้งจุดกลาง จากนั้นเมาส์จะขยับตามตำแหน่งใบหน้า
- หลับตาค้างแล้วลืมตาเพื่อคลิก ระบบนับจากจำนวนเฟรมที่ตรวจไม่เจอดวงตา

| หลับตานาน | ผล |
|---|---|
| 6–29 เฟรม | คลิกซ้าย |
| 30–59 เฟรม | คลิกขวา |
| สั้นหรือนานกว่านั้น | ไม่คลิก |

**เรียกพยาบาล (ปุ่ม Nurse Call)**

ส่งข้อความเข้า LINE ได้ 5 แบบ: เรียกทั่วไป, น้ำ/อาหาร, เข้าห้องน้ำ, ปวด/ไม่สบาย และฉุกเฉิน

## วิธีติดตั้ง

ต้องมี Windows, เว็บแคม, Visual Studio (เลือกติดตั้ง C++ และ C++/CLI support), .NET Framework 4.7.2 ขึ้นไป และ OpenCV 4.12

1. เปิด `project222/Assignment_project/Assignment_project.sln`
2. แก้ path ของ OpenCV ใน Project Properties (Include Directories และ Library Directories) ให้ตรงกับเครื่อง
3. ตั้งค่า LINE Messaging API เป็น environment variable แล้วปิดเปิด Visual Studio ใหม่

```powershell
setx LINE_CHANNEL_TOKEN "channel access token ของคุณ"
setx LINE_USER_ID "user id ของผู้รับ"
```

4. Build แบบ x64 แล้วรัน ไฟล์ `opencv_world4120d.dll` ต้องอยู่ใน PATH หรือข้างไฟล์ `.exe`
5. ถ้ารันไฟล์ `.exe` นอก Visual Studio ให้คัดลอก `haarcascade_frontalface_alt2.xml` และ `haarcascade_eye.xml` ไปไว้โฟลเดอร์เดียวกัน

**ห้ามเขียน token ลงในโค้ดหรือ commit ขึ้น Git**

## ข้อจำกัด

- ตำแหน่งเมาส์คำนวณจากตำแหน่งใบหน้าในภาพ ไม่ได้ติดตามลูกตา
- ปุ่มจับภาพหันซ้าย/ขวาบันทึกค่าไว้ แต่ยังไม่ได้นำมาใช้คำนวณ และยังไม่โหลด `calibration.txt` กลับมาใช้
- แสงน้อยหรือใส่แว่นอาจทำให้ตรวจตาผิดและคลิกเอง
- เป็นโปรเจกต์ทดลอง ไม่ใช่อุปกรณ์ทางการแพทย์

## ที่มา

ต่อยอดจากโค้ดใน [Achira03/Face_detection](https://github.com/Achira03/Face_detection)
