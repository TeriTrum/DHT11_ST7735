file ảnh em quên chưa đổi tên, nó là dữ liệu em ghi lại được trong 8 giây với 4 môi trường khác nhau
về phần code thì ở trong thư mục core 
trong thư mục core thì các file header ở thư mục Inc còn các file main và file .c ở thư mục src
file main bao gồm code hiển thị các chữ trên màn hình ST7735 và gọi các hàm của DHT7735 ở file .c

ý tưởng hiển thị chữ trên ST7735 là
bit 0 là bit bg, bit 1 là bit màu
| 0 | 0 | 1 | 0 |
| 0 | 1 | 1 | 0 |    --> số 1 hiện lên màn hình
| 0 | 0 | 1 | 0 |
| 0 | 0 | 1 | 0 |
và khai báo cả tọa độ x y để xác định được muốn viết chữ ở vị trí nào
ví dụ muốn viết chữ "Hello world" thì phải có hàm để vẽ từng pixel một bao gồm tọa độ x, y, màu chữ, màu bg và font (hàm drawPixel)
muốn ghép các pixel thành 1 chữ, ví dụ chữ "H" thì ta phải khai báo hàm drawChar, Font7x10 như trong file main
ví dụ như chữ H sẽ là        0x4400, 0x4400, 0x4400, 0x7C00, 0x4400, 0x4400, 0x4400, 0x4400, 0x0000, 0x0000,  // H
thì khi hiển thị lên TFT thì nó hiểu là 0100010000000000 nhưng ta khai báo độ rộng của 1 chữ là 7 nên sẽ in ra 0100010
nếu ta ghép chúng lại thì sẽ là
0 1 0 0 0 1 0
0 1 0 0 0 1 0
0 1 0 0 0 1 0 
0 1 1 1 1 1 0 
0 1 0 0 0 1 0
0 1 0 0 0 1 0
0 1 0 0 0 1 0 
0 0 0 0 0 0 0
0 0 0 0 0 0 0   //chữ H đã hiện ra
nếu muốn viết nhiều chữ để ra chữ Hello thì khai báo hàm drawString

còn về phía DHT11

Cần các hàm delay (để sensor hoạt động được đúng như trong datasheet) với đơn vị là micro giây nhưng hàm HAL_Delay chỉ hỗ trợ đến mili giây -> phải biết dung timer
Prescaler: bộ chia tần, max: 65535
Period (ARR)
f CNT = fs/(PSC + 1)    (ARR = 0) không quan tâm đến period
Lưu ý t = 1/f CNT   (chỉ cần làm sao để f CNT = 1MHz thì t = 1us)
Data sheet
|     start     |                   5 byte du lieu                      
|-------------->|      PNDA     PTDA     PNND     PTND    Check sum
|               |   |        |        |        |        |           |
| 5byte du lieu |   
|<--------------|     PNND: phần nguyên nhiệt độ, PNDA: phần nguyên độ ẩm
|               |     PTND: phần thực nhiệt độ, PTDA: phần thực độ ẩm
VDK           DHT11
sau đó khai báo các hàm để DHT nhận diện được các xung như trong datasheet để nó bắt đầu nhận dữ liệu (5 byte) và có thể in ra được
