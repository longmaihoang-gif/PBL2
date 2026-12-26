# ĐẠI HỌC ĐÀ NẴNG
# TRƯỜNG ĐẠI HỌC BÁCH KHOA
## KHOA CÔNG NGHỆ THÔNG TIN

---

# BÁO CÁO DỰ ÁN CƠ SỞ LẬP TRÌNH (PBL2)
### ĐỀ TÀI: XÂY DỰNG HỆ THỐNG QUẢN LÝ KHO HÀNG VÀ ĐIỂM BÁN HÀNG BÁN LẺ (RETAIL POS & INVENTORY MANAGEMENT SYSTEM)

* **Sinh viên thực hiện:**
  1. **Phạm Quốc Khánh** — Lớp: 25T_DT4
  2. **Mai Hoàng Long** — Lớp: 25T_DT4
* **Giảng viên hướng dẫn:** Thầy/Cô Bộ môn Công nghệ Phần mềm

*Đà Nẵng, Tháng 11 Năm 2026*

---

## MỤC LỤC
1. [LỜI MỞ ĐẦU](#lời-mở-đầu)
2. [1. GIỚI THIỆU ĐỀ TÀI](#1-giới-thiệu-đề-tài)
   - [1.1. Lý do chọn đề tài](#11-lý-do-chọn-đề-tài)
   - [1.2. Mục tiêu nghiên cứu](#12-mục-tiêu-nghiên-cứu)
   - [1.3. Phạm vi và đối tượng áp dụng](#13-phạm-vi-và-đối-tượng-áp-dụng)
3. [2. PHÂN TÍCH CHỨC NĂNG HỆ THỐNG](#2-phân-tích-chức-năng-hệ-thống)
   - [2.1. Phân hệ Xác thực & Quản lý Tài khoản (Auth & Accounts)](#21-phân-hệ-xác-thực--quản-lý-tài-khoản-auth--accounts)
   - [2.2. Phân hệ Quản lý Hàng hóa & Kho hàng (Inventory & Products)](#22-phân-hệ-quản-lý-hàng-hóa--kho-hàng-inventory--products)
   - [2.3. Phân hệ Bán lẻ, Giỏ hàng & Hóa đơn (POS, Cart & Orders)](#23-phân-hệ-bán-lẻ-giỏ-hàng--hóa-đơn-pos-cart--orders)
4. [3. THIẾT KẾ CẤU TRÚC DỮ LIỆU](#3-thiết-kế-cấu-trúc-dữ-liệu)
   - [3.1. Phát biểu bài toán (Input & Output)](#31-phát-biểu-bài-toán-input--output)
   - [3.2. Phân tích và ứng dụng cấu trúc dữ liệu trong hệ thống](#32-phân-tích-và-ứng-dụng-cấu-trúc-dữ-liệu-trong-hệ-thống)
     - [3.2.1. Bảng băm (Hash Table) với thuật toán DJB2 & Separate Chaining](#321-bảng-băm-hash-table-với-thuật-toán-djb2--separate-chaining)
     - [3.2.2. Danh sách liên kết đôi (Doubly Linked List)](#322-danh-sách-liên-kết-đôi-doubly-linked-list)
     - [3.2.3. Các thuật toán bổ trợ và đánh giá độ phức tạp](#323-các-thuật-toán-bổ-trợ-và-đánh-giá-độ-phức-tạp)
     - [3.2.4. Sơ đồ khối các thuật toán trọng tâm (Flowcharts)](#324-sơ-đồ-khối-các-thuật-toán-trọng-tâm-flowcharts)
5. [4. PHÂN TÍCH HƯỚNG ĐỐI TƯỢNG VÀ TRIỂN KHAI HỆ THỐNG](#4-phân-tích-hướng-đối-tượng-và-triển-khai-hệ-thống)
   - [4.1. Cấu trúc hệ thống hướng đối tượng (Kiến trúc 5 tầng)](#41-cấu-trúc-hệ-thống-hướng-đối-tượng-kiến-trúc-5-tầng)
     - [4.1.1. Thể hiện 4 đặc trưng OOP](#411-thể-hiện-4-đặc-trưng-oop)
     - [4.1.2. Chi tiết các lớp và mối quan hệ (Class & Relations)](#412-chi-tiết-các-lớp-và-mối-quan-hệ-class--relations)
   - [4.2. Kết quả thực nghiệm](#42-kết-quả-thực-nghiệm)
     - [4.2.1. Giao diện chính của chương trình](#421-giao-diện-chính-của-chương-trình)
     - [4.2.2. Kết quả thực thi các ca kiểm thử chính](#422-kết-quả-thực-thi-các-ca-kiểm-thử-chính)
     - [4.2.3. Nhận xét và đánh giá](#423-nhận-xét-và-đánh-giá)
6. [KẾT LUẬN VÀ HƯỚNG PHÁT TRIỂN](#kết-luận-và-hướng-phát-triển)
   - [a. Kết luận](#a-kết-luận)
   - [b. Hướng phát triển](#b-hướng-phát-triển)
7. [TÀI LIỆU THAM KHẢO](#tài-liệu-tham-khảo)

---

## LỜI MỞ ĐẦU

Trong bối cảnh nền kinh tế số và xu hướng bán lẻ hiện đại (Smart Retail), nhu cầu quản lý hàng hóa chính xác, xuất nhập tồn minh bạch và thanh toán tức thì tại điểm bán (Point of Sale - POS) là yếu tố sống còn của mọi doanh nghiệp và cửa hàng tiện lợi. Đối với sinh viên ngành Công nghệ Thông tin, việc xây dựng một hệ thống phần mềm quản lý bán lẻ không chỉ đòi hỏi kiến thức sâu rộng về mặt giao diện người dùng mà còn là thước đo khả năng vận dụng tổng hợp hai trụ cột nền tảng: **Lập trình hướng đối tượng (OOP)** và **Cấu trúc dữ liệu & Giải thuật (DSA)**.

Được sự định hướng từ Khoa Công nghệ Thông tin - Trường Đại học Bách Khoa, Đại học Đà Nẵng, nhóm sinh viên chúng em gồm hai thành viên: **Phạm Quốc Khánh** và **Mai Hoàng Long** đã đăng ký và thực hiện đề tài: *"Xây dựng hệ thống Quản lý kho hàng và Điểm bán lẻ (Retail POS & Inventory Management System)"* trong khuôn khổ học phần Dự án cơ sở lập trình (PBL2).

Hệ thống được phát triển với triết lý thiết kế mộc mạc, tường minh, kiểm soát tuyệt đối bộ nhớ RAM thông qua con trỏ thuần, tự xây dựng từ đầu các cấu trúc dữ liệu kinh điển (Bảng băm, Danh sách liên kết đôi) mà không phụ thuộc vào các thư viện trừu tượng hóa có sẵn của STL (`std::map`, `std::list`). Đồng thời, đồ án áp dụng giao diện đồ họa tương tác cao bằng thư viện **Dear ImGui** trên nền tảng **GLFW / OpenGL3**.

Chúng em xin gửi lời cảm ơn chân thành đến quý Thầy/Cô Bộ môn Công nghệ Phần mềm đã tận tình hướng dẫn, truyền đạt kiến thức và đóng góp những ý kiến quý báu trong suốt quá trình hoàn thiện đồ án. Do kiến thức và kinh nghiệm thực tế còn trong giai đoạn hoàn thiện, báo cáo khó tránh khỏi những thiếu sót nhất định. Nhóm kính mong nhận được sự chỉ dẫn và đóng góp từ phía quý Thầy/Cô để đề tài được hoàn thiện hơn nữa.

*Đà Nẵng, ngày 23 tháng 11 năm 2026*  
**Nhóm sinh viên thực hiện:**  
Phạm Quốc Khánh  
Mai Hoàng Long

---

## 1. GIỚI THIỆU ĐỀ TÀI

### 1.1. Lý do chọn đề tài
Quản lý chuỗi bán lẻ vừa và nhỏ tại Việt Nam hiện nay vẫn còn gặp nhiều khó khăn: thất thoát kho hàng, tình trạng thực phẩm hết hạn không được cảnh báo kịp thời, sai sót trong khâu tính tiền và độ trễ khi tra cứu sản phẩm có số lượng lớn. Việc nghiên cứu xây dựng một hệ thống POS kết hợp quản lý kho không chỉ giải quyết bài toán thực tế mà còn giúp sinh viên:
- Làm chủ ngôn ngữ C++ chuẩn (Modern C++ gnu++17).
- Trải nghiệm bài toán tối ưu hóa thời gian thực thi: Thay vì duyệt mảng tuyến tính $O(N)$, hệ thống sử dụng Bảng băm (Hash Table) băm chuỗi DJB2 để đưa thời gian tra cứu sản phẩm và tài khoản về trung bình $O(1)$.
- Hiểu rõ việc quản lý tài nguyên bộ nhớ động (Heap Allocation) và cơ chế dọn dẹp chống rò rỉ rác (Memory Leak Prevention).

### 1.2. Mục tiêu nghiên cứu
1. **Về mặt Cấu trúc dữ liệu & Thuật toán:**
   - Tự lập trình cấu trúc **Bảng băm (HashTable)** sử dụng phương pháp Separate Chaining (mỗi bucket là một danh sách liên kết đôi) và cơ chế tái cấu trúc nở rộng bảng (Rehashing).
   - Tự lập trình cấu trúc **Danh sách liên kết đôi (Doubly Linked List)** làm nền tảng mô phỏng Ngăn xếp (Stack LIFO) phục vụ giỏ hàng và cơ chế Hoàn tác (Undo).
   - Tự cài đặt thuật toán phân tích chuỗi CSV theo chuẩn quốc tế **RFC 4180** có khả năng xử lý dấu phẩy nằm trong cặp ngoặc kép.
2. **Về mặt Kỹ thuật phần mềm & Lập trình Hướng đối tượng:**
   - Xây dựng hệ thống theo **Kiến trúc phân tầng (5-Layered Architecture)**: Phân tách rõ ràng giữa Tầng thực thể & CTDL cơ sở (Foundation), Tầng truy xuất tệp CSV (Data Access), Tầng lưu trữ bộ nhớ (Storage / Repository), Tầng dịch vụ nghiệp vụ (Service / Manager) và Tầng giao diện (Presentation).
   - Ứng dụng trọn vẹn 4 tính chất OOP: Trừu tượng hóa (`Entity`), Kế thừa (`ShopItem` $\rightarrow$ `FoodItem`, `ElectronicItem`), Đóng gói (Encapsulation) và Đa hình động (`dynamic_cast` tại Runtime).
   - Áp dụng mẫu thiết kế **Write-Through Pattern**: Dữ liệu thay đổi trên RAM sẽ được đồng bộ tức thời xuống tệp đĩa cứng CSV.
3. **Về mặt Ứng dụng & Trải nghiệm người dùng:**
   - Tích hợp giao diện trực quan Dear ImGui kết hợp GLFW/OpenGL3 đạt tốc độ khung hình 60 FPS, hỗ trợ chủ đề Dark Theme hiện đại và phông chữ tiếng Việt UTF-8.

### 1.3. Phạm vi và đối tượng áp dụng
- **Phạm vi hệ thống:** Ứng dụng độc lập (Standalone Desktop Application) chạy trên hệ điều hành Windows x64.
- **Đối tượng người dùng:**
  - *Quản trị viên / Chủ cửa hàng (Admin):* Quản lý danh mục hàng hóa, kiểm soát số lượng tồn kho, xem cảnh báo hết date/hết hàng, theo dõi báo cáo doanh thu và quản lý danh sách tài khoản khách hàng.
  - *Khách hàng / Thu ngân (User):* Tra cứu sản phẩm, chọn hàng vào giỏ, hoàn tác món vừa nhặt, thanh toán trừ số dư ví điện tử và nhận phiếu in hóa đơn bán lẻ dạng file văn bản `.txt`.

---

## 2. PHÂN TÍCH CHỨC NĂNG HỆ THỐNG

Hệ thống được thiết kế thành 3 phân hệ chức năng tương hỗ chặt chẽ với nhau:

```
┌────────────────────────────────────────────────────────────────────────┐
│                   HỆ THỐNG QUẢN LÝ BÁN LẺ & KHO HÀNG                   │
└───────────────────────────────────┬────────────────────────────────────┘
          ┌─────────────────────────┼─────────────────────────┐
          ▼                         ▼                         ▼
┌───────────────────┐     ┌───────────────────┐     ┌───────────────────┐
│ 1. PHÂN HỆ XÁC THỰC│     │ 2. PHÂN HỆ KHO HÀNG│     │ 3. PHÂN HỆ BÁN LẺ │
│   & TÀI KHOẢN     │     │   & SẢN PHẨM      │     │   & HÓA ĐƠN       │
├───────────────────┤     ├───────────────────┤     ├───────────────────┤
│- Đăng nhập/Đăng ký│     │- Quản lý đa hình  │     │- Giỏ hàng (Cart)  │
│- Phân quyền Role  │     │  (Food/Electronic)│     │- Giữ chỗ (SoftRes)│
│- Đổi mật khẩu     │     │- Thêm/Sửa/Xóa kho │     │- Hoàn tác (Undo)  │
│- Quản lý ví tiền  │     │- Cảnh báo tồn thấp│     │- Thanh toán (Pay) │
│  (Nạp/Trừ số dư)  │     │- Cảnh báo cận date│     │- Xuất hóa đơn .txt│
└───────────────────┘     └───────────────────┘     └───────────────────┘
```

### 2.1. Phân hệ Xác thực & Quản lý Tài khoản (Auth & Accounts)
- **Đăng ký tài khoản (`Register`):** Tiếp nhận thông tin từ người dùng (Tên đăng nhập, Mật khẩu, Họ tên, Quyền hạn ban đầu, Số dư nạp khởi tạo). Hệ thống kiểm tra tính duy nhất của `Username` qua Bảng băm $O(1)$. Tự động cấp phát mã định danh `UID` duy nhất thông qua cơ chế quản lý chỉ số toàn cục `GUID`.
- **Đăng nhập (`Login`):** Kiểm tra tên đăng nhập tồn tại trong kho `AccountStorage`. Đối chiếu chuỗi mật khẩu qua hàm `VerifyPassword()`. Thiết lập con trỏ phiên làm việc `currentAccount` và xác định quyền hạn `Role` (Admin = 0, User = 1).
- **Đăng xuất (`Logout`):** Hủy con trỏ phiên làm việc `currentAccount = nullptr`, xóa trạng thái giỏ hàng và đưa ứng dụng về màn hình đăng nhập.
- **Đổi mật khẩu (`ChangePassword`):** Khách hàng/Admin nhập mật khẩu cũ và mật khẩu mới. Hệ thống xác thực mật khẩu cũ hợp lệ rồi cập nhật mật khẩu mới đồng thời trên RAM và ghi xuyên xuống tệp `Data/Accounts.csv`.
- **Quản lý ví điện tử nội bộ (`Wallet`):** Mỗi tài khoản sở hữu một đối tượng ví tiền (`UserWallet`). Hỗ trợ thao tác nạp tiền (`Wallet::AddMoney` qua `getWallet().AddMoney()`) phục vụ nạp quỹ tại quầy và trừ tiền thanh toán (`Account::costBalance` ủy quyền xuống `Wallet::CostMoney`).

### 2.2. Phân hệ Quản lý Hàng hóa & Kho hàng (Inventory & Products)
- **Quản lý đa hình mặt hàng (Polymorphic Inventory):**
  - Hệ thống lưu trữ thống nhất các sản phẩm thông qua con trỏ lớp cơ sở `ShopItem*`.
  - Mặt hàng thực phẩm (`FoodItem`): Quản lý thêm Ngày sản xuất (`ManufactureDate`) và Hạn sử dụng (`ExpiryDate`).
  - Mặt hàng điện tử (`ElectronicItem`): Quản lý thêm Thời gian bảo hành (`WarrantyMonths`) và Công suất vận hành (`PowerWatts`).
- **Thao tác quản trị kho (CRUD):**
  - Thêm sản phẩm mới (`AddProduct`): Kiểm tra trùng lặp mã sản phẩm `ProductID`, cấp phát động trên Heap và lưu vào Bảng băm cùng file `Data/Products.csv`.
  - Cập nhật thông tin (`UpdateProduct`): Tự động nhận diện kiểu sản phẩm bằng `dynamic_cast` để cập nhật đúng các trường thuộc tính đặc thù.
  - Cập nhật số lượng tồn kho (`UpdateQuantity`) & Thay đổi đơn giá (`UpdatePrice`).
  - Xóa sản phẩm (`RemoveProduct`): Xóa phần tử khỏi Bảng băm, giải phóng vùng nhớ con trỏ bằng `delete` và đồng bộ lại tệp CSV.
- **Phân tích và cảnh báo nghiệp vụ (`ProductService`):**
  - *Tìm kiếm gần đúng (`SearchByName`):* Cho phép người dùng gõ từ khóa không dấu hoặc viết hoa/viết thường tùy ý, hệ thống chuẩn hóa chuỗi về chữ thường và tìm kiếm chuỗi con.
  - *Lọc theo phân loại (`GetByCategory`):* Phân tách nhanh danh sách theo nhóm `"Food"` hoặc `"Electronics"`.
  - *Cảnh báo tồn kho thấp (`GetLowStockProducts`):* Quét toàn bộ kho hàng và lọc các sản phẩm có `QuantityRemaining < 5` để cảnh báo Admin nhập thêm hàng.
  - *Cảnh báo thực phẩm cận date / hết hạn (`GetExpiringFoodProducts`):* Sử dụng phép so sánh chuỗi theo chuẩn ISO 8601 đối với định dạng `YYYY-MM-DD` để phát hiện các lô thực phẩm có ngày hết hạn nhỏ hơn hoặc bằng ngày mốc kiểm tra.

### 2.3. Phân hệ Bán lẻ, Giỏ hàng & Hóa đơn (POS, Cart & Orders)
- **Cơ chế Giữ chỗ kho hàng (Soft Reservation):**
  - Khi khách hàng nhấn "Thêm vào giỏ" (`Cart::AddItem`), hệ thống kiểm tra tồn kho. Nếu đủ số lượng, hệ thống **lập tức trừ tạm thời số lượng trong RAM**:
    $$\text{QuantityRemaining} = \text{QuantityRemaining} - \text{Quantity}$$
  - Cơ chế này đảm bảo tại một thời điểm, hai khách hàng không thể chọn vượt quá số lượng thực tế của kho hàng.
- **Cơ chế Hoàn tác Ngăn xếp LIFO (Undo Mechanism):**
  - Giỏ hàng tổ chức dưới dạng danh sách liên kết đôi có con trỏ quản lý đỉnh đuôi `tail`.
  - Khi khách hàng chọn nhầm món và nhấn nút "Hoàn tác (Undo)", hệ thống lấy nút ở vị trí `tail`, tra cứu mã sản phẩm trong Bảng băm và **cộng trả lại tồn kho**, sau đó ngắt kết nối nút khỏi chuỗi và giải phóng bộ nhớ. Thao tác đạt độ phức tạp $O(1)$.
- **Quy trình Thanh toán đơn hàng (`OrderManager::Checkout`):**
  1. Kiểm tra giỏ hàng rỗng và kiểm tra số dư ví tài khoản: Nếu $\text{Balance} < \text{TotalAmount}$ $\rightarrow$ Hủy giao dịch, báo lỗi không đủ tiền.
  2. Khấu trừ trực tiếp số dư ví tài khoản khách hàng thông qua phương thức `costBalance`.
  3. Đồng bộ số dư tài khoản mới xuống `Data/Accounts.csv`.
  4. Lấy ngày giờ thực tế từ đồng hồ hệ thống theo chuẩn `YYYY-MM-DD HH:MM`.
  5. Tự động sinh mã đơn hàng tuần tự kế tiếp (ví dụ: `ORD1001`, `ORD1002`...).
  6. Tạo bản ghi đơn hàng `OrderRecord` và ghi nối tiếp (`Append`) vào cuối file `Data/Orders.csv`.
  7. Tự động xuất phiếu in nhiệt hóa đơn ra tệp `Invoices/HD_ORDxxxx.txt`.
  8. Dọn sạch giỏ hàng mà không hoàn trả tồn kho (vì giao dịch đã hoàn tất hợp lệ).
- **Thống kê doanh thu & Lọc báo cáo:**
  - Tính tổng doanh thu toàn cửa hàng bằng hàm `GetTotalRevenue()`.
  - Lọc danh sách hóa đơn theo khoảng thời gian `[fromDate, toDate]`.
  - Lọc lịch sử mua sắm cá nhân của từng khách hàng theo mã `UID`.

---

## 3. THIẾT KẾ CẤU TRÚC DỮ LIỆU

### 3.1. Phát biểu bài toán (Input & Output)
- **Đầu vào (Input):**
  - Tệp cơ sở dữ liệu `Data/Accounts.csv`: Danh sách tài khoản, mật khẩu, phân quyền, số dư.
  - Tệp cơ sở dữ liệu `Data/Products.csv`: Danh mục sản phẩm, đơn giá, tồn kho, thông tin bảo hành và hạn sử dụng.
  - Tệp cơ sở dữ liệu `Data/Orders.csv`: Lịch sử các đơn hàng đã thanh toán trong quá khứ.
  - Tương tác từ phía người dùng: Tên đăng nhập, từ khóa tìm kiếm, số lượng mua, mốc ngày lọc dữ liệu.
- **Đầu ra (Output):**
  - Màn hình đồ họa hiển thị danh sách dạng bảng (Dear ImGui Tables) với khả năng cuộn mượt mà.
  - Trạng thái kho và số dư ví được cập nhật đồng nhất trên cả RAM và tệp tin CSV (Write-Through).
  - Tệp văn bản hóa đơn bán lẻ `Invoices/HD_ORDxxxx.txt` được format căn cột ngay ngắn bằng thư viện `<iomanip>`.

### 3.2. Phân tích và ứng dụng cấu trúc dữ liệu trong hệ thống

#### 3.2.1. Bảng băm (Hash Table) với thuật toán DJB2 & Separate Chaining
Nhóm đã chủ động không dùng `std::unordered_map` mà tự lập trình khuôn mẫu lớp `template <typename T> class HashTable` trong [HashTable.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/HashTable.h).

* **Thuật toán băm chuỗi DJB2 (`HashFunction`):**
  Thuật toán do giáo sư Daniel J. Bernstein công bố, sử dụng một hằng số nguyên tố khởi tạo $5381$ kết hợp phép nhân với $33$:
  ```cpp
  int HashFunction(const std::string& key) const {
      unsigned long hash = 5381;
      int len = (int)key.length();
      for (int i = 0; i < len; i++) {
          unsigned char c = (unsigned char)key[i];
          hash = hash * 33 + c;
      }
      return (int)(hash % capacity);
  }
  ```
  *Phân tích toán học:* Số $33$ mang tính chất phân tán bit cực kỳ tối ưu khi kết hợp với số nguyên tố $5381$, giúp biến đổi các chuỗi có tiền tố giống nhau (như `"SP001"`, `"SP002"`) thành các giá trị băm trải đều trên toàn bộ không gian bảng, giảm thiểu tối đa hiện tượng đụng độ băm (Hash Collision).

* **Xử lý đụng độ bằng phương pháp Separate Chaining:**
  Khi xảy ra đụng độ ($key_1 \neq key_2$ nhưng ra cùng $index$), các phần tử tại bucket đó được nối với nhau thành một Danh sách liên kết đôi thông qua cấu trúc `HashNode<T>`:
  ```
  buckets[index] ──> [ Key 1 | Value 1 ] <───> [ Key 2 | Value 2 ] ──> nullptr
  ```
  Việc sử dụng con trỏ đôi (`prev`, `next`) cho phép thao tác xóa phần tử khỏi bucket đạt $O(1)$ ngay khi con trỏ node được định vị, không cần duyệt lại từ đầu bucket.

* **Thuật toán tái cấu trúc bảng (Rehash):**
  Khi hệ số tải vượt ngưỡng cho phép ($\text{LoadFactor} = \frac{\text{sizeCount} + 1}{\text{capacity}} > 0.75$), hệ thống tự động gọi hàm `Rehash()`:
  - Cấp phát mảng bucket mới có kích thước tăng gấp đôi: $\text{newCapacity} = \text{capacity} \times 2 + 1$.
  - Duyệt toàn bộ các node ở mảng cũ, tính toán lại vị trí băm mới và gắn vào mảng mới.
  - Giải phóng mảng bucket cũ bằng `delete[] buckets`.
  *Ý nghĩa:* Giữ cho độ dài trung bình của các danh sách liên kết tại mỗi bucket luôn $\le 2$, bảo đảm thời gian tìm kiếm thực tế luôn xấp xỉ $O(1)$.

* **Đánh giá độ phức tạp thuật toán:**
  - Tìm kiếm (`Search`): Tốt nhất và Trung bình đạt $O(1)$; Xấu nhất đạt $O(N)$ (khi hàm băm suy biến, toàn bộ khóa dồn vào 1 bucket).
  - Chèn (`Insert`): Trung bình $O(1)$; Khi kích hoạt Rehash đạt $O(N)$.
  - Xóa (`Remove`): Trung bình $O(1)$.

---

#### 3.2.2. Danh sách liên kết đôi (Doubly Linked List)
Được triển khai trong [DLinkedList.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/DLinkedList.h) và ứng dụng làm cấu trúc lưu trữ chính trong [Cart.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/Cart.h).

* **Cấu trúc nút (`Node<T>`):**
  Mỗi nút chứa giá trị `value`, con trỏ trỏ về nút trước `prev` và con trỏ trỏ tới nút sau `next`.
  - Phương thức `Insert(target)`: Tự động móc nối nút mới vào ngay sau nút hiện tại trong $O(1)$.
  - Phương thức `Remove()`: Nút tự ngắt hai liên kết `prev` và `next` với các nút lân cận trong $O(1)$ mà không làm đứt gãy chuỗi liên kết.

* **Ứng dụng làm Ngăn xếp Hoàn tác (Undo Stack) trong Giỏ hàng:**
  Trong lớp `Cart`, giỏ hàng duy trì 2 con trỏ:
  - `Node<CartItem>* head`: Quản lý nút đầu tiên của giỏ.
  - `Node<CartItem>* tail`: Quản lý nút cuối cùng của giỏ, đồng thời đóng vai trò là **Đỉnh của Ngăn xếp (Top of Stack)**.

  ```
  head ──────────┐                                      tail (Top of Stack)
                 ▼                                              ▼
          [ Món hàng 1 ] <───────> [ Món hàng 2 ] <───────> [ Món hàng 3 ]
  ```

  Khi khách hàng thực hiện `AddItem`: Node mới được gắn vào sau `tail` và `tail = newNode` $\rightarrow$ Độ phức tạp $O(1)$.  
  Khi khách hàng thực hiện `Undo`:
  1. Đọc dữ liệu từ đỉnh `tail->value` để lấy mã sản phẩm và số lượng.
  2. Hoàn trả tồn kho về Bảng băm `ProductStorage`.
  3. Lùi con trỏ đỉnh: `tail = tail->prev`.
  4. Thu hồi bộ nhớ node cũ bằng `toDelete->Remove(); delete toDelete;`.  
  $\rightarrow$ Thao tác hoàn tác chỉ mất đúng $O(1)$, hoàn toàn không cần duyệt vòng lặp.

---

#### 3.2.3. Các thuật toán bổ trợ và đánh giá độ phức tạp

1. **Thuật toán bóc tách CSV chuẩn RFC 4180 (`DataManager::ParseCSVLine`):**
   - Vận dụng mô hình Máy trạng thái hữu hạn (FSM) với biến cờ `bool insideQuotes = false;`.
   - Độ phức tạp: $O(L)$ với $L$ là độ dài dòng ký tự. Thuật toán duyệt qua dòng đúng 1 lần duy nhất, loại bỏ hoàn toàn nguy cơ xé vụn cột khi tên hàng hóa chứa dấu phẩy (ví dụ: `"Áo thun, màu đỏ"`).

2. **Thuật toán tìm kiếm chuỗi con không phân biệt hoa thường (`ProductService::SearchByName`):**
   - Chuẩn hóa toàn bộ từ khóa và chuỗi so sánh sang chữ thường bằng hàm `tolower()`.
   - Sử dụng hàm tìm chuỗi con `string::find()`.
   - Độ phức tạp: $O(M \times S)$ trong đó $M$ là số lượng sản phẩm trong kho và $S$ là độ dài chuỗi tên sản phẩm.

3. **Thuật toán so sánh mốc thời gian ISO 8601:**
   - Định dạng chuẩn: `YYYY-MM-DD`. Do độ dài cố định 10 ký tự và thứ tự giảm dần từ Năm $\rightarrow$ Tháng $\rightarrow$ Ngày, phép so sánh ký tự chuỗi nguyên thủy `str1 <= str2` có kết quả tương đương tuyệt đối với phép so sánh thời gian thực.
   - Độ phức tạp: $O(1)$, hoàn toàn không cần dùng thư viện `<chrono>` lạ, tránh được lỗi bẫy vấn đáp.

#### 3.2.4. Sơ đồ khối các thuật toán trọng tâm (Flowcharts)
Phần này trình bày sơ đồ khối (Flowchart) minh họa luồng xử lý chi tiết của các thuật toán cốt lõi trong hệ thống:

1. **Sơ đồ khối thuật toán Chèn và Tái cấu trúc Bảng băm (`HashTable::Insert` & `Rehash`):**
   - *Vị trí chèn hình:* `[Chèn Hình 3.1: Sơ đồ khối thuật toán HashTable::Insert và Rehash]`
   - *Mô tả ngắn:* Tính chỉ số băm bằng hàm DJB2, kiểm tra trùng khóa trong bucket, đánh giá ngưỡng tải (`LoadFactor > 0.75`) để quyết định gọi `Rehash()`, sau đó thêm nút mới vào đầu danh sách liên kết đôi của bucket.

2. **Sơ đồ khối thuật toán Hoàn tác giỏ hàng (`Cart::Undo`):**
   - *Vị trí chèn hình:* `[Chèn Hình 3.2: Sơ đồ khối thuật toán Cart::Undo]`
   - *Mô tả ngắn:* Kiểm tra giỏ hàng rỗng, đọc dữ liệu tại đỉnh `tail`, tra cứu sản phẩm trong Bảng băm để cộng hoàn trả tồn kho, lùi con trỏ `tail = tail->prev`, ngắt liên kết và giải phóng bộ nhớ nút cũ.

3. **Sơ đồ khối thuật toán Bóc tách dòng CSV chuẩn RFC 4180 (`DataManager::ParseCSVLine`):**
   - *Vị trí chèn hình:* `[Chèn Hình 3.3: Sơ đồ khối thuật toán ParseCSVLine]`
   - *Mô tả ngắn:* Khởi tạo cờ `insideQuotes = false`, duyệt từng ký tự để phân biệt dấu ngoặc kép thoát (`""`), dấu phẩy phân tách cột (khi ngoài ngoặc kép) và ký tự dữ liệu thông thường.

4. **Sơ đồ khối quy trình Thanh toán đơn hàng (`OrderManager::Checkout`):**
   - *Vị trí chèn hình:* `[Chèn Hình 3.4: Sơ đồ khối quy trình OrderManager::Checkout]`
   - *Mô tả ngắn:* Kiểm tra giỏ hàng và số dư ví, khấu trừ tiền, đồng bộ số dư xuống `Accounts.csv`, sinh mã đơn `ORDxxxx`, ghi nối tiếp `Orders.csv`, xuất hóa đơn `.txt` và dọn sạch giỏ hàng.

---

## 4. PHÂN TÍCH HƯỚNG ĐỐI TƯỢNG VÀ TRIỂN KHAI HỆ THỐNG

### 4.1. Cấu trúc hệ thống hướng đối tượng (Kiến trúc 5 tầng)
Hệ thống được tổ chức mạch lạc theo 5 tầng kiến trúc phân định trách nhiệm rõ ràng:

```
┌────────────────────────────────────────────────────────────────────────┐
│ TẦNG 5: GIAO DIỆN NGƯỜI DÙNG (Presentation - src/UI.cpp)               │
└───────────────────────────────────┬────────────────────────────────────┘
                                    │
┌───────────────────────────────────▼────────────────────────────────────┐
│ TẦNG 4: DỊCH VỤ & NGHIỆP VỤ (Service / Manager Layer)                  │
│   AuthManager  │   ProductService   │   OrderManager   │   Cart        │
└───────────────────────────────────┬────────────────────────────────────┘
                                    │
┌───────────────────────────────────▼────────────────────────────────────┐
│ TẦNG 3: QUẢN LÝ LƯU TRỮ RAM (Storage / Repository Layer - Write-Thru)  │
│   AccountStorage       │     ProductStorage     │     OrderStorage     │
└───────────────────────────────────┬────────────────────────────────────┘
                                    │
┌───────────────────────────────────▼────────────────────────────────────┐
│ TẦNG 2: KẾT NỐI TỆP TIN ĐĨA CỨNG (Data Access Layer - DataManager.cpp) │
└───────────────────────────────────┬────────────────────────────────────┘
                                    │
┌───────────────────────────────────▼────────────────────────────────────┐
│ TẦNG 1: THỰC THỂ & CẤU TRÚC DỮ LIỆU CƠ SỞ (Foundation Layer)           │
│   Entity (Base.h) │ Account │ ShopItem │ FoodItem │ ElectronicItem     │
│   HashTable.h     │ DLinkedList.h      │ Trade.h (Wallet)              │
└────────────────────────────────────────────────────────────────────────┘
```

#### 4.1.1. Thể hiện 4 đặc trưng OOP
1. **Tính trừu tượng (Abstraction):**
   Lớp cơ sở `Entity` trong [Base.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/Base.h) đóng vai trò là giao diện trừu tượng chung cho toàn bộ hệ thống với phương thức thuần ảo:
   ```cpp
   virtual std::string GetInfo() const = 0;
   ```
   Tất cả các thực thể nghiệp vụ (`Account`, `ShopItem`, `Cart`, `Wallet`) đều kế thừa và bắt buộc phải ghi đè (`override`) hàm này để mô tả bản thân.

2. **Tính kế thừa (Inheritance):**
   - `ShopItem` kế thừa từ `Entity`.
   - `FoodItem` (Thực phẩm) kế thừa từ `ShopItem`, bổ sung `ManufactureDate` và `ExpiryDate`.
   - `ElectronicItem` (Điện tử) kế thừa từ `ShopItem`, bổ sung `WarrantyMonths` và `PowerWatts`.
   - `Account` kế thừa từ `Entity`, tích hợp đối tượng ví `Wallet` (cũng kế thừa từ `Entity`).

3. **Tính đóng gói (Encapsulation):**
   - Tất cả các thuộc tính nhạy cảm như `Password`, `Balance`, bảng băm `productTable` đều được đặt trong phạm vi `private` hoặc `protected`.
   - Truy xuất thông qua các hàm Getter và Setter có kiểm tra điều kiện biên (Validation).
   - Áp dụng nguyên tắc phòng vệ bộ nhớ: Khai báo `private` cho Copy Constructor và Assignment Operator ở các lớp quản lý con trỏ (`HashTable`, `ProductStorage`, `Cart`) để ngăn chặn việc sao chép vùng nhớ ngầm gây lỗi **double-free crash**.

4. **Tính đa hình (Polymorphism) & `dynamic_cast`:**
   - Đa hình lưu trữ: Kho hàng sử dụng thống nhất bảng băm con trỏ lớp cơ sở `HashTable<ShopItem*>` (và trích xuất thành `vector<ShopItem*>` khi hiển thị). Khi đọc từ CSV, hệ thống tùy theo phân loại mà cấp phát động `new FoodItem(...)` hoặc `new ElectronicItem(...)`.
   - Đa hình lúc kiểm tra thực thi: Trong hàm `ProductStorage::SaveToFile()`, `ProductStorage::UpdateProduct()` và `ProductService::GetExpiringFoodProducts()`, hệ thống sử dụng toán tử:
     ```cpp
     FoodItem* food = dynamic_cast<FoodItem*>(item);
     ```
     Nếu `item` thực sự là thực phẩm, `food` sẽ nhận con trỏ hợp lệ để đọc ngày hết hạn; nếu không phải, `food` tự động nhận `nullptr` mà không làm sập ứng dụng.

---

### 4.2. Kết quả thực nghiệm

#### 4.2.1. Giao diện chính của chương trình
Chương trình được biên dịch và khởi chạy mượt mà thông qua kịch bản `build.bat` tích hợp thư viện **Dear ImGui (Docking/Master Branch)** và **GLFW 3.4**:
- **Màn hình Đăng nhập & Đăng ký (Login / Register Screen):** Cung cấp 2 tab chuyển đổi linh hoạt, tích hợp các nút tiện ích "Đăng nhập nhanh Admin" và "Đăng nhập nhanh User" phục vụ hội đồng chấm thi kiểm thử nhanh.
- **Màn hình Mua sắm dành cho Khách hàng (User POS View):** Bố cục chia đôi trực quan:
  - *Nửa bên trái:* Bảng danh mục sản phẩm (Mã, Tên, Giá bán, Tồn kho, Phân loại) kèm ô tìm kiếm thời gian thực.
  - *Nửa bên phải:* Giỏ hàng chi tiết hiển thị tổng tiền, nút **[Hoàn tác món vừa chọn (Undo)]** và nút **[Thanh toán đơn hàng]**.
- **Màn hình Quản trị dành cho Admin (Admin Management View):** Tích hợp 4 tab chuyên sâu:
  1. *Quản lý kho hàng:* Thêm sản phẩm mới, sửa giá bán, cập nhật số lượng tồn, xóa sản phẩm.
  2. *Cảnh báo nghiệp vụ:* Bảng cảnh báo sản phẩm sắp hết hàng (< 5) và Bảng cảnh báo thực phẩm cận date/hết hạn so với ngày hệ thống.
  3. *Báo cáo tài chính:* Thống kê tổng doanh thu, lọc đơn hàng theo khoảng ngày và hiển thị lịch sử mua bán.
  4. *Quản lý tài khoản:* Xem danh sách người dùng, nạp tiền ví cho khách hàng.

#### 4.2.2. Kết quả thực thi các ca kiểm thử chính (Test Cases)

| Mã kiểm thử | Mô tả kịch bản kiểm thử | Kết quả mong đợi | Kết quả thực tế | Đánh giá |
|:---|:---|:---|:---|:---:|
| **TC-01** | Đăng nhập tài khoản sai mật khẩu | Hệ thống báo lỗi `AUTH_ERR_WRONG_PASSWORD`, từ chối vào màn hình chính | Thông báo đỏ hiển thị, giữ nguyên màn hình đăng nhập | **ĐẠT** |
| **TC-02** | Thêm món hàng vượt quá số lượng tồn | Hệ thống từ chối thêm, không làm thay đổi giỏ hàng | Hàm `AddItem` trả về `false`, giỏ hàng giữ nguyên | **ĐẠT** |
| **TC-03** | Thêm vào giỏ và bấm Hoàn tác (Undo) | Món hàng bị gỡ khỏi giỏ, tồn kho trên RAM được cộng hoàn lại tức thì | `Cart::Undo` thu hồi node đuôi, `QuantityRemaining` trong Bảng băm tăng lại đúng số lượng | **ĐẠT** |
| **TC-04** | Thanh toán khi số dư ví không đủ | Hệ thống chặn giao dịch, không trừ tiền, không xuất hóa đơn | Hàm `costBalance` trả về `false`, giao diện báo số dư ví không đủ | **ĐẠT** |
| **TC-05** | Thanh toán thành công đủ tiền | Trừ tiền ví, ghi đơn vào `Orders.csv`, cập nhật `Accounts.csv`, xuất file `.txt` | File `Invoices/HD_ORDxxxx.txt` được tạo ra ngay ngắn, giỏ hàng được làm sạch | **ĐẠT** |
| **TC-06** | Tìm kiếm sản phẩm hoa/thường | Gõ `"bAnH"` vẫn tìm ra `"Bánh mì"` | Thuật toán `SearchByName` chuẩn hóa chuỗi và hiển thị chính xác kết quả | **ĐẠT** |
| **TC-07** | Đóng ứng dụng và mở lại | Toàn bộ dữ liệu tài khoản, tồn kho và đơn hàng mới phải được lưu nguyên vẹn | Cơ chế Write-Through lưu xuống CSV thành công, dữ liệu được nạp lại đầy đủ 100% | **ĐẠT** |

#### 4.2.3. Nhận xét và đánh giá
- **Ưu điểm:**
  - Code tuân thủ nghiêm ngặt chuẩn KISS (Keep It Simple & Student-friendly), không sử dụng cú pháp cao siêu hack não, mọi biến đếm vòng lặp đều dùng `int` và giải thích cặn kẽ được 100% dòng lệnh trước hội đồng.
  - Tự cài đặt trọn vẹn 2 cấu trúc dữ liệu cốt lõi (HashTable và DLinkedList) bằng con trỏ thuần, quản lý vòng đời bộ nhớ sạch sẽ, không rò rỉ RAM.
  - Kiến trúc phân tầng rõ ràng, tính module hóa cao, dễ bảo trì và mở rộng.
- **Hạn chế:**
  - Chưa hỗ trợ xử lý đa luồng (Multi-threading) đồng thời.
  - Định dạng lưu trữ CSV là tệp văn bản phẳng, chưa có cơ chế khóa tệp (File Locking) khi mở nhiều phiên bản cùng lúc.

---

## KẾT LUẬN VÀ HƯỚNG PHÁT TRIỂN

### a. Kết luận
Sau thời gian nghiên cứu và thực hiện đề tài, nhóm chúng em đã hoàn thành toàn diện các yêu cầu đặt ra cho học phần PBL2:
1. Xây dựng thành công ứng dụng Quản lý điểm bán lẻ và kho hàng hoạt động ổn định, chính xác và có tính ứng dụng thực tiễn cao.
2. Vận dụng nhuần nhuyễn lý thuyết Lập trình Hướng đối tượng và Cấu trúc Dữ liệu vào một bài toán phần mềm thực tế hoàn chỉnh.
3. Làm chủ kỹ năng gỡ lỗi (Debugging), quản lý bộ nhớ con trỏ trong C++ và kỹ năng xây dựng giao diện đồ họa hiện đại bằng Dear ImGui.

### b. Hướng phát triển
1. **Nâng cấp Cơ sở dữ liệu:** Chuyển đổi từ tệp phẳng CSV sang hệ quản trị cơ sở dữ liệu quan hệ nhẹ (như SQLite) để đảm bảo tính toàn vẹn dữ liệu (ACID) và tăng cường bảo mật.
2. **Mô hình Client - Server:** Nâng cấp kiến trúc thành ứng dụng mạng thông qua giao thức TCP/IP Socket, cho phép nhiều máy thu ngân POS cùng đồng bộ dữ liệu về một máy chủ quản lý kho tập trung.
3. **Mở rộng tính năng phần cứng:** Tích hợp đầu đọc mã vạch (Barcode Scanner) qua cổng COM/USB và sinh mã thanh toán VietQR tự động theo chuẩn Napas 247 để khách hàng quét mã chuyển khoản ngân hàng trực tiếp tại quầy.

---

## TÀI LIỆU THAM KHẢO

1. Bjarne Stroustrup, *The C++ Programming Language (4th Edition)*, Nhà xuất bản Addison-Wesley Professional, 2013.
2. Thomas H. Cormen, Charles E. Leiserson, Ronald L. Rivest, Clifford Stein, *Introduction to Algorithms (3rd Edition)*, Nhà xuất bản MIT Press, 2009.
3. Robert C. Martin, *Clean Architecture: A Craftsman's Guide to Software Structure and Design*, Prentice Hall, 2017.
4. Omar Cornut, *Dear ImGui: Bloat-free Graphical User interface for C++ with minimal dependencies*, https://github.com/ocornut/imgui, 2024.
5. Dan Bernstein, *The DJB2 Hash Function Algorithm*, http://www.cse.yorku.ca/~oz/hash.html, truy cập tháng 11/2026.
6. Y. Shafranovich, *RFC 4180: Common Format and MIME Type for Comma-Separated Values (CSV) Files*, Network Working Group, https://datatracker.ietf.org/doc/html/rfc4180, 2005.
7. Bộ môn Công nghệ Phần mềm - Khoa CNTT - Đại học Bách Khoa ĐHĐN, *Tài liệu hướng dẫn thực hiện Dự án cơ sở lập trình (PBL2)*, 2024.
