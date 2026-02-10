# Máy Tính Qt/QML với SQLite

Ứng dụng máy tính đơn giản được xây dựng bằng Qt/QML với các tính năng:
- Cộng, trừ, nhân, chia số nguyên và số thập phân
- Giao diện giống Windows Calculator
- Lưu trữ lịch sử tính toán bằng SQLite
- Xem lại lịch sử khi khởi động lại ứng dụng

## Yêu cầu hệ thống

- Qt 5.15 hoặc Qt 6.x
- Qt Creator 

## Cấu trúc dự án

```
Calculator/
├── Calculator.pro      
├── main.cpp         
├── calculator.h    
├── calculator.cpp   
├── database.h        
├── database.cpp     
├── main.qml          
├── CalcButton.qml    
├── qml.qrc         
└── README.md        
```

## Cách build và chạy

### Sử dụng Qt Creator (Khuyến nghị)

1. **Cài đặt Qt Creator**
   - Tải từ: https://www.qt.io/download
   - Chọn Qt for Open Source Development

2. **Mở dự án**
   - Mở Qt Creator
   - File → Open File or Project
   - Chọn file `Calculator.pro`

3. **Cấu hình Kit**
   - Qt Creator sẽ tự động phát hiện kit
   - Chọn Desktop Qt phù hợp với hệ thống của bạn

4. **Build và Run**
   - Nhấn nút Run (▶) hoặc Ctrl+R
   - Hoặc Build → Build Project "Calculator"

## Tính năng
### Các phép tính được hỗ trợ:
- ✅ Cộng (+)
- ✅ Trừ (-)
- ✅ Nhân (×)
- ✅ Chia (÷)
- ✅ Phần trăm (%)
- ✅ Đổi dấu (+/-)
- ✅ Số thập phân (.)

  <img width="509" height="859" alt="image" src="https://github.com/user-attachments/assets/8334258a-60cb-4963-b134-7f1ae76e2b35" />

  

### Các nút chức năng:
- **C**: Xóa tất cả
- **CE**: Xóa entry hiện tại
- **⌫**: Xóa ký tự cuối
- **=**: Tính toán kết quả

### Lịch sử tính toán:
- Tự động lưu mỗi phép tính
- Xem lịch sử qua menu ☰ → Lịch sử
- Click vào lịch sử để sử dụng lại kết quả
- Xóa tất cả lịch sử qua menu ☰ → Xóa lịch sử

<img width="528" height="877" alt="image" src="https://github.com/user-attachments/assets/f29e20f4-6e77-439f-9400-9c64e97ebc61" />


```

## Mở rộng trong tương lai

- [ ] Hỗ trợ căn bậc hai (√)
- [ ] Hỗ trợ bình phương (x²)
- [ ] Hỗ trợ nghịch đảo (1/x)
- [ ] Theme tối/sáng
- [ ] Export lịch sử ra CSV
- [ ] Phím tắt bàn phím

