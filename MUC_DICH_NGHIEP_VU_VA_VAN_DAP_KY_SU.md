# 🧠 TƯ DUY KỸ SƯ PHẦN MỀM: MỤC ĐÍCH NGHIỆP VỤ, KIẾN TRÚC HỆ THỐNG & PHẢN BIỆN VẤN ĐÁP (PBL2)

> **Mục đích tài liệu:** Trả lời các câu hỏi *"Tại sao thiết kế như vậy mà không làm cách khác?"* của giảng viên hội đồng chấm thi, đồng thời giải thích mục đích **Nghiệp vụ (Business)** và **Hệ thống (System)** của từng hàm trong toàn bộ Backend.

---

# PHẦN 1: TƯ DUY KỸ SƯ — TẠI SAO CHỌN THIẾT KẾ NÀY MÀ KHÔNG CHỌN CÁCH KHÁC?

Đây là những câu hỏi "xoáy" kinh điển nhất mà thầy cô hay dùng để kiểm tra xem sinh viên hiểu bản chất kỹ thuật hay chỉ code theo quán tính:

### 1. Tại sao lúc dùng `struct`, lúc lại dùng `class`?
* **Quy ước kỹ sư:** Trong C++, `struct` và `class` chỉ khác nhau ở quyền mặc định (`public` vs `private`), nhưng dùng lẫn lộn sẽ làm người đọc không phân biệt được đâu là dữ liệu thuần, đâu là thực thể có ràng buộc.
* **Áp dụng trong đồ án:**
  * **Dùng `struct` cho Bản ghi dữ liệu thuần (Data Bag / DTO) & Mắt xích cấu trúc dữ liệu:** `Node<T>` (`DLinkedList.h`), `HashNode<T>` (`HashTable.h`), `CartItem` (`Cart.h`), `OrderRecord` (`OrderStorage.h`). Chúng không có logic bảo mật nội bộ, cần truy xuất trực tiếp các trường (`item.SubTotal`, `node->next`) cho gọn và nhanh.
  * **Dùng `class` cho Thực thể có Nghiệp vụ, Bảo mật & Quản lý tài nguyên:** `Account`, `Wallet`, `Cart`, `HashTable`, `*Storage`, `*Manager`, `*Service`. Các lớp này **phải giấu trạng thái nhạy cảm** (`Password`, `Balance`, `head`/`tail`, `buckets`) vào `private` để chặn code bên ngoài sửa bậy (ví dụ: không thể tự gán `Balance = 999999999` hay làm đứt dây liên kết của `Cart`).

### 2. Tại sao tách `ProductStorage` (Repo) và `ProductService`, không gộp làm 1 file cho gọn?
* **Nguyên lý Đơn trách nhiệm (Single Responsibility Principle):**
  * **`ProductStorage` (Repository Layer):** Chỉ chịu trách nhiệm **lưu trữ & đồng bộ RAM $\leftrightarrow$ CSV** (CRUD: Thêm, Sửa, Xóa, Tra cứu chính xác theo khóa chính `ProductID` $O(1)$) và quản lý vòng đời con trỏ Heap (`new`/`delete`).
  * **`ProductService` (Business Logic Layer):** Chỉ chịu trách nhiệm **nghiệp vụ bán hàng & phân tích** (tìm gần đúng không phân biệt hoa/thường `SearchByName`, lọc danh mục `GetByCategory`, cảnh báo tồn kho thấp `GetLowStockProducts`, cảnh báo thực phẩm hết hạn `GetExpiringFoodProducts`).
* **Lợi ích hệ thống:** Nếu sau này nâng cấp kho từ file CSV sang SQLite/MySQL, ta chỉ sửa duy nhất lớp `Storage` mà **không đụng một dòng nào** trong `Service` hay giao diện `UI`.

### 3. Tại sao biến `Entity` thành lớp trừu tượng (`virtual GetInfo() const = 0;`) thay vì lớp thường?
* **Về mặt Hệ thống:** `Entity` chỉ là khái niệm trừu tượng đại diện chung cho mọi đối tượng trong cửa hàng (Tài khoản, Ví, Hàng hóa, Giỏ hàng, Kệ hàng). Nếu để lớp thường, lập trình viên có thể tạo ra biến `Entity e;` rỗng ruột (không bán được, không đăng nhập được).
* **Về mặt Kỷ luật nhóm:** Dùng `= 0` biến trình biên dịch thành **người kiểm tra tự động** — bất kỳ lớp con nào kế thừa `Entity` mà quên viết hàm `GetInfo()` sẽ bị chặn ngay lúc biên dịch, tránh lỗi in thiếu thông tin khi vận hành.

### 4. Tại sao lưu kho hàng bằng `HashTable<ShopItem*>` mà không dùng `HashTable<ShopItem>` hoặc `vector<ShopItem>`?
* **Tại sao dùng `HashTable` thay vì `vector`?** Tra cứu theo `ProductID` (khi bán hàng, khi `Cart::Undo`, khi cập nhật tồn kho) và `Username` (khi đăng nhập) đạt trung bình **$O(1)$** thay vì duyệt tuyến tính $O(N)$.
* **Tại sao bên trong là con trỏ `ShopItem*` mà không phải đối tượng `ShopItem`?**
  1. **Tránh cắt cụt đối tượng (Object Slicing):** Nếu lưu `ShopItem` (không có `*`), khi nhét `FoodItem` hay `ElectronicItem` vào bảng, toàn bộ phần riêng (`ExpiryDate`, `WarrantyMonths`) sẽ bị **cắt mất sạch**. Con trỏ `ShopItem*` giữ nguyên đối tượng con hoàn chỉnh trên Heap.
  2. **Chia sẻ tham chiếu tức thì:** `ProductStorage` và `Cart` cùng trỏ vào đúng một vùng nhớ sản phẩm trên Heap, nên khi `Cart::AddItem` trừ tạm `QuantityRemaining`, màn hình kho lập tức thấy tồn kho giảm theo mà không cần đồng bộ bản sao.

### 5. Tại sao dùng `dynamic_cast<FoodItem*>` mà không ép kiểu kiểu cũ `(FoodItem*)`?
* `(FoodItem*)item` là **ép kiểu mù quáng** không kiểm tra kiểu thật tại Runtime: nếu `item` thực chất là `ElectronicItem`, máy tính vẫn ép rồi đọc nhầm ô nhớ gây **Crash (Segmentation Fault)**.
* `dynamic_cast` đọc **RTTI (thông tin kiểu gắn qua `vptr` của hàm `virtual`)** ngay lúc chạy: đúng là `FoodItem` thì trả về địa chỉ hợp lệ, sai loại thì trả về **`nullptr` an toàn tuyệt đối**.

### 6. Tại sao mọi hàm trong `DataManager` đều là `static`?
* `DataManager` là **Stateless Utility Class** (lớp tiện ích không giữ trạng thái riêng — không có biến thành viên nào). Dùng `static` cho phép bất kỳ Storage nào gọi thẳng `DataManager::ReadCSV(...)` mà không tốn RAM và thao tác thừa để khởi tạo đối tượng `DataManager dm;`.

### 7. Tại sao tự viết `ParseCSVLine` thay vì dùng `stringstream` cắt theo dấu `,`?
* Dữ liệu thực tế trong cửa hàng có thể chứa dấu phẩy bên trong tên hoặc mô tả sản phẩm (ví dụ: `"Banh mi, cha lua"`). Cắt theo dấu `,` thông thường sẽ **làm vỡ cột CSV**, sai lệch toàn bộ các cột phía sau. `ParseCSVLine` cài đặt máy trạng thái `insideQuotes` chuẩn **RFC 4180** xử lý chuẩn xác dấu phẩy và dấu ngoặc kép lồng nhau `""`.

### 8. Tại sao phải đặt Copy Constructor & `operator=` trong `private` ở `HashTable`, `Cart`, `ProductStorage`, `OrderStorage`, `OrderManager`?
* Đây là các lớp đang **trực tiếp nắm giữ con trỏ thô (`buckets`, `head`/`tail`, `ShopItem*`, hoặc trỏ tới Storage dùng chung)** *(riêng `AccountStorage` cũng tự động bị chặn sao chép gián tiếp do chứa `HashTable<Account>`)*. Nếu C++ tự sinh hàm copy mặc định (Shallow Copy), khi vô tình truyền tham trị hay gán `Cart a = b;`, hai đối tượng sẽ cùng trỏ vào một vùng nhớ Heap. Khi đối tượng thứ nhất hủy (`delete`), đối tượng thứ hai hủy tiếp sẽ gây **lỗi `double-free` làm sập chương trình**. Khai báo `private` mà không định nghĩa là cách khóa cứng an toàn theo chuẩn C++ trước C++11 (và cực kỳ dễ giải thích vấn đáp).

### 9. Tại sao dùng `Search()` trả về `T*` (và thành `ShopItem**` khi `T = ShopItem*`) thay vì trả về `T`?
* **Nghiệp vụ cần sửa trực tiếp dữ liệu gốc:** Khi `Cart::Undo` hoàn trả tồn kho hoặc `AccountStorage::UpdatePassword` đổi mật khẩu, ta cần sửa thẳng vào dữ liệu gốc đang nằm trong `HashNode`, **không phải sửa bản copy**.
* Trả về `T*` (địa chỉ của `current->value` trong `HashNode`) vừa phân biệt được **"không tìm thấy" (`nullptr`)** mà không cần tạo giá trị giả, vừa cho phép sửa trực tiếp trong $O(1)$.

### 10. Tại sao dùng `unsigned long long` cho tiền tệ và `YYYY-MM-DD` cho ngày tháng?
* **Tiền tệ (`Balance`, `TotalAmount`):** Dùng `unsigned long long` để tránh tràn số khi tổng doanh thu lên đến hàng tỷ VNĐ và đảm bảo ví tiền không bao giờ biểu diễn số âm sai logic.
* **Ngày tháng (`YYYY-MM-DD`):** Tuân thủ chuẩn **ISO 8601** (năm đứng trước, tháng giữa, ngày cuối, cố định 10 ký tự). Nhờ vậy phép so sánh chuỗi nguyên thủy `d1 <= d2` cho kết quả chính xác tuyệt đối với thời gian thực với độ phức tạp $O(1)$, không cần dùng thư viện ngoài `<chrono>`.

---

# PHẦN 2: MỤC ĐÍCH NGHIỆP VỤ & HỆ THỐNG CỦA TỪNG HÀM TRONG TẤT CẢ CÁC FILE

---

## 1. `Libraries/Base.h` — Chuẩn hóa Thực thể Hệ thống

| Hàm / Thành viên | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `Entity(name)` | Gắn tên hiển thị cho mọi đối tượng trong cửa hàng (tên khách, tên món hàng, tên giỏ). | Khởi tạo thuộc tính dùng chung tại một nơi duy nhất (DRY). |
| `virtual ~Entity()` | Cho phép hủy an toàn mọi thực thể khi hết vòng đời. | Bắt buộc phải có `virtual` để khi `delete` qua con trỏ cha `Entity*`, destructor lớp con vẫn chạy, chống **Memory Leak**. |
| `virtual GetInfo() const = 0` | Ép mọi đối tượng nghiệp vụ phải biết tự mô tả thông tin tóm tắt của mình. | Biến `Entity` thành lớp trừu tượng (cấm tạo đối tượng vô nghĩa) và kích hoạt **vtable** cho tính Đa hình. |
| `getName()` / `setName()` | Đọc và đổi tên đối tượng (ví dụ đổi tên tài khoản hoặc tên sản phẩm). | Đóng gói truy cập thuộc tính `protected: Name`, ngăn mã nguồn bên ngoài (`UI`, `Cart`, `Storage`, `Service`) truy xuất trực tiếp. |

---

## 2. `Libraries/DLinkedList.h` — Cấu trúc Liên kết Đôi

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `Node(val, prev, next)` | Đóng gói một mắt xích dữ liệu (một món trong giỏ hoặc một phần tử trong bucket). | Khởi tạo con trỏ `prev`/`next` về `nullptr` tránh con trỏ rác (uninitialized pointer). |
| `Insert(Node<T>* target)` | Thêm một món mới nối tiếp ngay sau món hiện tại trong giỏ hàng. | Thao tác nối 4 liên kết con trỏ đạt **$O(1)$**, không phải dời mảng như `vector`. |
| `Remove()` | Rút một món ra khỏi chuỗi liên kết (khi Undo hoặc xóa phần tử bảng băm). | Tự vá liên kết giữa nút trước và nút sau trong **$O(1)$** và cô lập con trỏ `prev`/`next` của nút bị gỡ về `nullptr` trước khi `delete`. |

---

## 3. `Libraries/HashTable.h` — Chỉ mục Tra cứu Tốc độ Cao

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `HashFunction(key)` | Biến mã sản phẩm (`SP01`) hoặc tên đăng nhập (`admin`) thành số vị trí lưu trữ. | Cài đặt thuật toán **DJB2** ($hash = hash \times 33 + c$) phân tán đều khóa, giảm tối đa đụng độ bucket. |
| `Rehash()` | Mở rộng sức chứa kho chỉ mục khi số lượng hàng hóa/tài khoản tăng mạnh. | Khi hệ số tải $> 0.75$, cấp phát mảng mới gấp đôi ($2 \times capacity + 1$) và băm lại để duy trì tốc độ tra cứu **$O(1)$**. |
| `Insert(key, value)` | Đăng ký thêm khóa mới hoặc cập nhật đè nếu khóa đã tồn tại. | Xử lý xung đột bằng Separate Chaining (gắn vào đầu bucket trong $O(1)$) và tự kích hoạt `Rehash()`. |
| `Search(key)` / `Get(key)` | Tra cứu đích danh tài khoản khi đăng nhập hoặc sản phẩm khi quét mã bán hàng. | Trả về `T*` (địa chỉ gốc trong bảng) trong **$O(1)$** để sửa trực tiếp hoặc trả `nullptr` nếu không tồn tại. |
| `Contains(key)` | Kiểm tra xem tên đăng nhập hoặc mã sản phẩm đã bị trùng chưa trước khi tạo mới. | Tránh ghi đè nhầm dữ liệu cũ bằng cách kiểm tra `Search(key) != nullptr`. |
| `Remove(key)` | Xóa tài khoản hoặc xóa sản phẩm ngừng kinh doanh khỏi chỉ mục tìm kiếm. | Tìm và giải phóng `HashNode` khỏi chuỗi liên kết đôi của bucket, cập nhật `sizeCount--`. |
| `Clear()` | Dọn sạch toàn bộ dữ liệu trên RAM khi nạp lại file hoặc tắt ứng dụng. | Duyệt mọi bucket `delete` từng node để thu hồi 100% bộ nhớ Heap. |
| `Size()`, `IsEmpty()`, `GetCapacity()` | Kiểm tra quy mô dữ liệu đang quản lý trên RAM. | Cung cấp số liệu kiểm tra trạng thái nội bộ trong $O(1)$. |
| `GetAllValues()` | Trích xuất toàn bộ danh sách để hiển thị bảng hàng hóa / tài khoản lên giao diện. | Gom dữ liệu phân tán trong các bucket về một `vector<T>` liên tục cho UI dễ duyệt vẽ bảng. |

---

## 4. `Libraries/Item.h` — Mô hình Hóa Hàng hóa Đa hình

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `ShopItem(...)` | Lưu thông tin chung của mọi mặt hàng bán lẻ (Mã, Tên, Loại, Giá, Tồn, Mô tả). | Làm lớp cha chuẩn hóa cấu trúc dữ liệu hàng hóa, giữ con trỏ chung `ShopItem*`. |
| `FoodItem(...)` | Quản lý hàng thực phẩm cần theo dõi Ngày sản xuất (`NSX`) và Hạn sử dụng (`HSD`). | Kế thừa `ShopItem`, ép cứng `Category = "Food"` để đồng nhất phân loại. |
| `ElectronicItem(...)` | Quản lý hàng điện máy cần theo dõi Thời gian bảo hành và Công suất (`W`). | Kế thừa `ShopItem`, ép cứng `Category = "Electronics"`. |
| `GetInfo()` (ở 3 lớp) | Xuất mô tả chi tiết đúng theo từng loại mặt hàng (thực phẩm hiện HSD, điện máy hiện bảo hành). | Ghi đè đa hình (`override`) từ `Entity`, nối thêm chuỗi đặc thù từ `ShopItem::GetInfo()`. |

---

## 5. `Libraries/Trade.h` & `Libraries/Account.h` — Ví tiền & Tài khoản

### `Trade.h` (`Wallet`)
| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `AddMoney(amount)` | Nạp tiền vào ví điện tử của khách hàng tại quầy. | Cộng dồn vào biến `private Balance` an toàn. |
| `CostMoney(amount)` | Khấu trừ tiền khi khách thanh toán đơn hàng. | Kiểm tra điều kiện `Balance >= amount` trước khi trừ; chặn hoàn toàn trạng thái ví bị âm. |
| `TransferMoney(target, amount)` | Chuyển tiền giữa hai ví nội bộ. | Kiểm tra tự chuyển (`this == &target`) và đảm bảo tính nguyên tử logic: trừ được bên gửi mới cộng bên nhận. |
| `GetMoneyCount()` / `getBalance()` | Xem số dư ví hiện tại của khách. | Cung cấp quyền chỉ đọc (`const`) cho UI hiển thị. |
| `GetInfo()` | Xuất thông tin tóm tắt ví tiền. | Hiện thực hợp đồng trừu tượng của `Entity`. |

### `Account.h` (`Account`)
| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `GetNextGUID()` | Cấp mã định danh khách hàng (`UID`) tự động tăng (1001, 1002...) không trùng lặp. | Dùng biến `static` cục bộ trong hàm để tương thích chuẩn biên dịch C++ cũ/mới mà không cần khai báo biến toàn cục ngoài file `.cpp`. |
| `Account(...)` (2 Constructors) | Hỗ trợ 2 kịch bản: (1) Đăng ký tài khoản mới tự cấp UID; (2) Nạp tài khoản cũ từ CSV giữ nguyên UID cũ và đồng bộ mốc `GUID`. | Tránh trùng lặp UID khi khởi động lại chương trình từ dữ liệu CSV cũ. |
| `VerifyPassword(input)` | Kiểm tra mật khẩu người dùng nhập lúc đăng nhập hoặc đổi mật khẩu. | Bảo vệ `Password` ở phạm vi `private` — bên ngoài chỉ nhận kết quả đúng/sai chứ không can thiệp logic so sánh nội bộ. |
| `costBalance(amount)` | Trừ tiền ví của tài khoản khi thanh toán. | Ủy quyền (Delegation) xuống `UserWallet.CostMoney(amount)`. |
| `GetInfo()` | Xuất hồ sơ tóm tắt tài khoản (UID, Username, Quyền, Số dư). | Ghi đè `Entity::GetInfo()` phục vụ log/hiển thị. |

---

## 6. `Libraries/Shop.h` — Mô hình Kệ hàng & Cửa hàng

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `ShopShelf::GetInfo()` | Báo cáo số loại mặt hàng đang trưng bày trên một quầy kệ. | Triển khai hàm thuần ảo của `Entity` cho đối tượng kệ hàng. |
| `Shop::GetInfo()` | Báo cáo tổng số quầy kệ của cửa hàng. | Triển khai hàm thuần ảo của `Entity` cho đối tượng cửa hàng tổng thể. |

---

## 7. `Libraries/DataManager.h` & `.cpp` — Tầng Giao tiếp Tệp CSV

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `ParseCSVLine(line)` | Đọc chính xác dữ liệu dòng văn bản kể cả khi tên hàng chứa dấu phẩy. | Cài đặt máy trạng thái `insideQuotes` chuẩn **RFC 4180** (xử lý `""` thành `"` và loại bỏ `\r`). |
| `EscapeCSV(text)` | Đảm bảo tên hàng hoặc mô tả có dấu phẩy/ngoặc kép khi lưu xuống file không làm hỏng bảng Excel/CSV. | Tự động bọc `""` và nhân đôi dấu ngoặc kép bên trong chuỗi trước khi xuất ra file. |
| `ReadCSV(...)` | Nạp bảng dữ liệu thô từ đĩa cứng lên bộ nhớ. | Đọc tệp bằng `ifstream`, tùy chọn bỏ qua dòng tiêu đề (`skipHeader`), tách từng dòng thành ma trận 2 chiều `vector<vector<string>>`. |
| `WriteCSV(...)` | Lưu đè toàn bộ bảng dữ liệu hiện tại xuống tệp CSV (khi sửa/xóa dòng cũ). | Mở file bằng `ofstream` chế độ ghi đè, xuất header và escape từng ô dữ liệu. |
| `AppendCSVRow(...)` | Ghi bổ sung 1 dòng mới xuống cuối tệp (khi có đơn hàng mới hoặc đăng ký mới). | Mở file với cờ **`ios::app`** để ghi nối tiếp ở $O(1)$ mà không phải đọc/viết lại toàn bộ file cũ. *(Việc ánh xạ sang `Account`, `ShopItem*`, `OrderRecord` được tách riêng sang các lớp `*Storage` để `DataManager` giữ vai trò CSV Engine độc lập).* |

---

## 8. `Libraries/AccountStorage.h` & `.cpp` — Kho Tài khoản (Repository)

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `LoadFromFile()` | Nạp danh sách tài khoản ngay khi mở phần mềm. | Đọc CSV an toàn (có `try-catch` chống crash nếu file lỗi định dạng số) và đẩy vào `HashTable<Account>`. |
| `SaveToFile()` | Đồng bộ toàn bộ tài khoản xuống `Accounts.csv`. | Xuất toàn bộ giá trị từ bảng băm qua `DataManager::WriteCSV`. |
| `GetByUsername(username)` | Tra cứu hồ sơ người dùng khi đăng nhập hoặc nạp tiền. | Gọi `accountTable.Search(username)` đạt **$O(1)$**. |
| `Exists(username)` | Chống tạo trùng tên đăng nhập khi đăng ký tài khoản mới. | Kiểm tra nhanh trong bảng băm ở $O(1)$. |
| `AddAccount(acc)` | Lưu tài khoản vừa đăng ký vào hệ thống. | **Write-Through:** Thêm vào `accountTable` trên RAM + gọi `AppendCSVRow` ghi ngay xuống đĩa. |
| `UpdatePassword(user, newPass)` | Lưu mật khẩu mới khi người dùng đổi mật khẩu. | Sửa thẳng đối tượng trên RAM qua con trỏ và gọi `SaveToFile()` đồng bộ đĩa. |
| `UpdateAccount(acc)` | Lưu số dư ví mới (sau khi nạp tiền / thanh toán) hoặc quyền hạn mới. | Ghi đè đối tượng trong bảng băm và đồng bộ ngay xuống `Accounts.csv`. |
| `RemoveAccount(username)` | Xóa tài khoản vi phạm hoặc ngừng sử dụng. | Xóa khỏi bảng băm RAM và lưu đè lại CSV. |
| `GetAllAccounts()` | Lấy danh sách toàn bộ tài khoản cho Admin quản lý. | Trích xuất mảng `vector<Account>` từ bảng băm. |

---

## 9. `Libraries/AuthManager.h` & `.cpp` — Nghiệp vụ Xác thực & Phiên làm việc

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `Login(user, pass)` | Xác thực người dùng vào hệ thống, trả về mã lỗi chi tiết (`AUTH_ERR_WRONG_PASSWORD`...) để UI báo đúng nguyên nhân. | Tra cứu $O(1)$ qua `AccountStorage`, đối chiếu mật khẩu và gắn con trỏ phiên `currentAccount`. |
| `Logout()` | Kết thúc phiên làm việc của người dùng hiện tại để người khác đăng nhập. | Đặt `currentAccount = nullptr` mà không làm hủy dữ liệu tài khoản trong `AccountStorage`. |
| `IsLoggedIn()`, `GetCurrentAccount()`, `GetCurrentRole()` | Cho giao diện biết ai đang đăng nhập và có quyền Admin hay User để mở đúng màn hình chức năng. | Truy xuất trạng thái phiên hiện tại. |
| `Register(...)` | Tạo tài khoản khách hàng/nhân viên mới ngay trên giao diện. | Kiểm tra input rỗng, kiểm tra trùng username qua `AccountStorage::Exists`, rồi lưu Write-Through. |
| `ChangePassword(oldPass, newPass)` | Cho phép tài khoản đang đăng nhập tự đổi mật khẩu bảo mật. | Xác thực phiên đang đăng nhập + kiểm tra mật khẩu cũ trước khi gọi `AccountStorage::UpdatePassword`. |

---

## 10. `Libraries/ProductStorage.h` & `.cpp` — Kho Hàng hóa (Repository)

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `~ProductStorage()` | Dọn dẹp toàn bộ kho hàng khi tắt chương trình. | Duyệt từng con trỏ `ShopItem*` trong bảng băm để gọi `delete`, chống **Memory Leak**. |
| `LoadFromFile()` / `SaveToFile()` | Nạp danh mục kho lúc khởi động và đồng bộ lại `Products.csv` mỗi khi kho biến động. | Tự giải phóng con trỏ cũ trước khi nạp lại tránh rò rỉ bộ nhớ. |
| `GetByID(productID)` | Lấy chính xác món hàng theo mã SP (khi sửa hàng, bán hàng). | Tra cứu `productTable.Search()` trong **$O(1)$**. |
| `Exists(productID)` | Ngăn Admin thêm hai sản phẩm trùng mã `ProductID`. | Kiểm tra $O(1)$ qua `productTable.Contains()`. |
| `AddProduct(newItem)` | Nhập một mặt hàng mới vào kho cửa hàng. | **Write-Through:** Lưu con trỏ vào bảng băm + ghi đè ngay xuống `Products.csv`. |
| `UpdateProduct(updatedItem)` | Cập nhật thông tin sản phẩm (kể cả NSX/HSD hoặc Bảo hành/Công suất). | Dùng `dynamic_cast` để cập nhật đúng các trường riêng của `FoodItem`/`ElectronicItem` rồi lưu CSV. |
| `UpdateQuantity(id, newQty)` | Cập nhật số lượng tồn kho sau khi nhập hàng hoặc sau khi khách thanh toán xong. | Kiểm tra `newQty >= 0` rồi cập nhật RAM + lưu CSV. |
| `UpdatePrice(id, newPrice)` | Điều chỉnh giá bán sản phẩm. | Kiểm tra `newPrice >= 0` rồi cập nhật RAM + lưu CSV. |
| `RemoveProduct(id)` | Xóa mặt hàng ngừng kinh doanh khỏi kho. | Gỡ khỏi bảng băm + gọi `delete` thu hồi Heap + đồng bộ lại `Products.csv`. |
| `GetAllProducts()` | Cung cấp danh sách toàn bộ hàng hóa trên kệ. | Trả về `vector<ShopItem*>` từ bảng băm. |
| `GetTableRef()` | Cung cấp quyền truy cập bảng băm cho `Cart` thực hiện hoàn kho khi Undo/Clear. | Trả về tham chiếu `&productTable` (không copy bảng băm). |

---

## 11. `Libraries/ProductService.h` & `.cpp` — Nghiệp vụ Thông minh Kho hàng

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `SearchByName(keyword)` | Giúp khách/thu ngân tìm sản phẩm theo tên gần đúng mà không cần nhớ mã SP hay phân biệt hoa/thường. | Chuyển từ khóa và tên sản phẩm về chữ thường (`tolower`) rồi tìm chuỗi con bằng `find()`. |
| `GetByCategory(category)` | Lọc nhanh danh sách chỉ gồm `"Food"` hoặc `"Electronics"`. | Duyệt danh sách từ `ProductStorage`, tách theo trường `Category`. |
| `GetLowStockProducts(threshold)` | Cảnh báo Admin những mặt hàng sắp hết (mặc định `< 5`) để nhập hàng kịp thời. | Quét kho so sánh `QuantityRemaining < threshold`. |
| `IsDateExpiredOrNear(exp, alert)` | Kiểm tra một mốc hạn sử dụng đã chạm hoặc quá ngày cảnh báo chưa. | Kiểm tra định dạng `YYYY-MM-DD` an toàn (tránh crash nếu dữ liệu `"-"`), sau đó so sánh chuỗi chuẩn ISO 8601 trong $O(1)$. |
| `GetExpiringFoodProducts(alertDate)` | Lọc danh sách thực phẩm cận date hoặc quá hạn để thanh lý/tiêu hủy. | Kết hợp `dynamic_cast<FoodItem*>` (chỉ xét thực phẩm, bỏ qua đồ điện tử) và hàm `IsDateExpiredOrNear`. |

---

## 12. `Libraries/Cart.h` & `.cpp` — Giỏ hàng & Hoàn tác Ngăn xếp

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `AddItem(product, quantity)` | Khách nhặt sản phẩm vào giỏ, đồng thời giữ chỗ tồn kho (**Soft Reservation**) để không bị bán vượt số lượng còn. | Kiểm tra tồn kho, trừ tạm `product->QuantityRemaining`, tạo `Node<CartItem>` mới chèn vào `tail` trong **$O(1)$**. |
| `Undo(productTable, undoneItem)` | Khách bấm hoàn tác để bỏ món vừa thêm gần nhất khỏi giỏ hàng. | Hoạt động như **Stack LIFO**: lấy dữ liệu tại `tail`, tra bảng băm cộng trả tồn kho, lùi `tail = tail->prev`, gọi `Remove()` và `delete` node trong **$O(1)$**. |
| `Clear(productTableToRestore)` | Phục vụ 2 trường hợp: (1) Khách hủy giỏ/đăng xuất $\rightarrow$ trả lại tồn kho; (2) Thanh toán xong $\rightarrow$ dọn sạch giỏ. | Nếu tham số khác `nullptr`, tra bảng băm hoàn trả từng món; duyệt vòng lặp `delete` từng node (lưu `nextNode` trước khi `delete` tránh đọc vùng nhớ đã giải phóng). |
| `GetTotalAmount()` | Tính tổng số tiền khách phải trả cho toàn bộ giỏ hàng. | Duyệt từ `head` đến `nullptr` cộng dồn `SubTotal` (đơn giá đã được snapshot lúc thêm vào giỏ). |
| `GetItemCount()`, `IsEmpty()` | Kiểm tra giỏ hàng có trống không và đang có bao nhiêu mục hàng. | Truy xuất nhanh qua `totalItems` và `head == nullptr` trong $O(1)$. |
| `ToVector()` | Đưa danh sách món trong giỏ lên bảng giao diện ImGui để khách xem. | Chuyển đổi cấu trúc danh sách liên kết sang `vector<CartItem>`. |
| `GetItemsSummary()` | Tạo chuỗi tóm tắt (VD: `"Banh mi (x2); Sua (x1)"`) để lưu gọn vào 1 ô trong `Orders.csv`. | Nối chuỗi theo định dạng phân cách `"; "` phục vụ lưu trữ CSV. |
| `GetInfo()` / `PrintCart()` | Hiển thị thông tin giỏ hàng tổng quan hoặc in bảng giỏ hàng ra console. | Ghi đè `Entity::GetInfo()` và định dạng bảng với `<iomanip>`. |
| `ExportReceiptTXT(...)` | In phiếu hóa đơn bán lẻ chi tiết cho khách ngay sau khi thanh toán thành công. | Xuất file `.txt` căn lề cột ngay ngắn bằng `setw`, `left`, `right`. |

---

## 13. `Libraries/OrderStorage.h` & `.cpp` — Kho Đơn hàng (Repository)

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `LoadFromFile()` / `SaveToFile()` | Nạp lịch sử hóa đơn từ `Orders.csv` khi mở app và lưu lại khi cần ghi đè toàn bộ. | Đồng bộ giữa `vector<OrderRecord>` trên RAM và đĩa cứng qua `DataManager`. |
| `AddOrder(order)` | Ghi nhận một hóa đơn vừa thanh toán thành công vào sổ lịch sử. | **Write-Through tối ưu:** Đẩy vào `orderList` trên RAM và dùng `DataManager::AppendCSVRow` nối thêm đúng 1 dòng cuối file CSV ($O(1)$ thao tác đĩa). |
| `GetOrderByID(orderID)` | Tra cứu chi tiết một hóa đơn cụ thể theo mã `ORD...`. | Duyệt `orderList`, trả về con trỏ hằng `const OrderRecord*` (chỉ đọc, chống sửa lịch sử hóa đơn). |

---

## 14. `Libraries/OrderManager.h` & `.cpp` — Điều phối Thanh toán & Thống kê

| Hàm | Mục đích Nghiệp vụ (Business) | Mục đích Hệ thống (System) |
|:---|:---|:---|
| `SetOrderStorage(...)` / `SetAccountStorage(...)` | Kết nối `OrderManager` với các kho dữ liệu cần thiết. | Áp dụng **Dependency Injection** (tiêm phụ thuộc), giúp module hóa và dễ kiểm thử độc lập. |
| `GetCurrentDateTime()` | Tự động ghi nhận đúng ngày giờ thực tế lúc khách bấm thanh toán mà không cần nhập tay. | Gọi hàm chuẩn `<ctime>` (`time`, `localtime`, `strftime`) đọc đồng hồ hệ điều hành theo chuẩn `YYYY-MM-DD HH:MM`. |
| `GenerateOrderID()` | Tự động cấp mã hóa đơn tuần tự (`ORD1001`, `ORD1002`...) không bị trùng. | Quét các mã `ORD...` hiện có, tìm số lớn nhất `maxID` và trả về `"ORD" + to_string(maxID + 1)`. |
| `IsDateBeforeOrEqual` / `IsDateInRange` | Kiểm tra xem một đơn hàng có nằm trong khoảng ngày lọc báo cáo không. | Kiểm tra định dạng ngày an toàn (`IsValidDatePrefixSafe`), cắt lấy 10 ký tự `YYYY-MM-DD` và so sánh chuỗi chuẩn ISO 8601 (không throw exception). |
| `Checkout(...)` | Thực hiện toàn bộ quy trình thanh toán tại quầy (kiểm tra ví $\rightarrow$ trừ tiền $\rightarrow$ lưu số dư $\rightarrow$ tạo đơn $\rightarrow$ lưu CSV $\rightarrow$ in `.txt` $\rightarrow$ xóa giỏ). | Điều phối đồng bộ 4 thực thể (`Cart`, `Account`, `AccountStorage`, `OrderStorage`) theo đúng thứ tự an toàn: **chỉ khi trừ tiền ví thành công mới lưu đơn hàng và xóa giỏ**. |
| `GetTotalRevenue()` / `GetTotalOrderCount()` | Báo cáo tổng doanh thu và tổng số đơn hàng đã bán cho Admin. | Duyệt `orderList` cộng dồn `TotalAmount` bằng kiểu `unsigned long long` tránh tràn số. |
| `FilterByDate(from, to)` | Thống kê đơn hàng theo ngày/tháng để Admin theo dõi kinh doanh. | Lọc từ `GetAllOrders()` bằng `IsDateInRange`. |
| `FilterByCustomer(uid)` | Hiển thị "Lịch sử mua hàng cá nhân" riêng cho từng khách hàng đăng nhập. | Lọc các bản ghi `OrderRecord` khớp với `UID` của tài khoản đang đăng nhập. |

Analyzed DLinkedList.h:L1-47
Analyzed HashTable.h:L1-35
Analyzed Cart.h:L1-45

Nắm đúng **bản chất** chỗ này thì không bao giờ phải học vẹt nữa:

Trong C++, `struct` và `class` có sức mạnh như nhau, chỉ khác mặc định `public` vs `private`. Vậy **bản chất của việc chọn `struct` hay `class`** nằm ở câu hỏi:
> *"Thứ này có cần **khóa cửa bảo vệ trạng thái bên trong** không, hay nó chỉ là **viên gạch / túi đựng dữ liệu** để thằng khác cầm lên dùng trực tiếp?"*

---

### 1. Bản chất vì sao `Node` trong `DLinkedList.h` dùng `struct`?

Nhìn vào [DLinkedList.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/DLinkedList.h#L7-L10):
```cpp
template <typename T>
struct Node {
    T value;
    Node<T>* prev;
    Node<T>* next;
    ...
};
```
`Node` dùng `struct` (mặc định mọi thứ `public`) vì **3 bản chất sau**:

1. **`Node` chỉ là "một toa tàu / mắt xích", KHÔNG phải "người lái tàu":**
   * Bản thân 1 `Node` không quản lý toàn bộ danh sách (nó không giữ `head`, `tail`, không đếm `totalItems`, không giữ luật bán hàng gì cả).
   * Thằng thực sự làm chủ và điều khiển các `Node` là lớp **`Cart`** (ở ngoài). Để `Cart` làm việc được, `Cart` **bắt buộc phải đụng trực tiếp vào `node->prev`, `node->next`, `node->value`** liên tục khi `AddItem`, `Undo`, `Clear`.

2. **Mở `public` để nối/ngắt con trỏ $O(1)$ gọn gàng, tránh "đẻ" hàm vô ích:**
   * Nếu đổi `Node` thành `class` rồi nhét `value`, `prev`, `next` vào `private`: lúc đó ở bên ngoài (`Cart`), chỉ để đọc một câu `tail->prev` hay `tail->value.ProductID`, bạn phải viết thêm cả đống hàm `getPrev()`, `setPrev()`, `getNext()`, `setNext()`, `getValue()`...
   * Làm vậy code dài dòng, đọc rối mắt mà **chẳng bảo vệ thêm được gì** (vì bản thân `Node` là cấu trúc hạ tầng cấp thấp sinh ra chỉ để chứa 3 ô nhớ đó). *(Hoặc phải khai báo `friend class Cart;` rất gò bó, vì `Node<T>` là template dùng chung cho nhiều nơi).*

3. **Quyền sống chết nằm ở lớp chủ (`Cart`), không nằm ở `Node`:**
   * Người tạo `new Node(...)` và gọi `delete` giải phóng nó là `Cart`, không phải tự bản thân `Node`. Lớp `Cart` mới là thứ phải bảo vệ `head`/`tail`, còn từng viên gạch `Node` cứ để trần ra cho `Cart` lắp ráp nhanh nhất có thể.

---

### 2. Soi quy luật chung cho TẤT CẢ các chỗ khác trong PBL2

Toàn bộ dự án PBL2 của bạn chia làm 2 phe rất rõ ràng — **không hề dùng bừa**:

#### Phe 1: Dùng `struct` — "Viên gạch & Túi đựng dữ liệu thuần" (Mở `public`)
Đặc điểm chung: Không có bí mật cần giấu, không tự kiểm soát điều kiện nghiệp vụ, các lớp khác hoặc `UI` chỉ cần đọc/gán trực tiếp các trường cho nhanh:
1. **`Node<T>`** ([DLinkedList.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/DLinkedList.h#L7)): Mắt xích cho `Cart` thao tác nối dây `prev`/`next`.
2. **`HashNode<T>`** ([HashTable.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/HashTable.h#L9-L17)): Mắt xích trong mỗi bucket của bảng băm (`key`, `value`, `next`, `prev`) để `HashTable` tự do chèn/xóa/rehash.
3. **`CartItem`** ([Cart.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/Cart.h#L14-L26)): Túi đựng 6 thông tin của 1 dòng hàng trong giỏ (`ProductID`, `ProductName`, `Quantity`, `UnitPrice`, `SubTotal`...). Giao diện `UI` lấy ra in bảng cho tiện.
4. **`OrderRecord`** ([OrderStorage.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/OrderStorage.h#L9-L19)): Túi đựng 6 cột của 1 dòng hóa đơn (`OrderID`, `UID`, `CustomerName`, `OrderDate`, `TotalAmount`, `ItemsSummary`) để lưu/đọc CSV và in bảng lịch sử.

#### Phe 2: Dùng `class` — "Cỗ máy có luật lệ & Giữ tài nguyên" (Khóa `private`)
Đặc điểm chung: Bên trong có **thứ nhạy cảm hoặc dễ hỏng toàn hệ thống nếu bên ngoài sờ tay sửa bậy**:
1. **`Cart`** ([Cart.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/Cart.h#L31-L40)) và **`HashTable`** ([HashTable.h](file:///c:/Users/QUOC%20KHANH/OneDrive/Desktop/code/PBL2/Libraries/HashTable.h#L23-L28)):
   * Nếu để `head`, `tail`, `buckets`, `sizeCount` ra `public` như `struct`, chỉ cần bên ngoài lỡ tay gán `cart.tail = nullptr;` hoặc `table.sizeCount = 0;` là **đứt dây liên kết, rò rỉ RAM (Memory Leak), hoặc `double-free` sập chương trình ngay**.
   * Bắt buộc dùng `class` khóa `private` để ép mọi thao tác phải đi qua cửa an toàn (`AddItem`, `Undo`, `Insert`, `Remove`).
2. **`Account`** và **`Wallet`**:
   * Có `Password` và `Balance`. Nếu để `struct` (`public`), chỗ khác có thể gán thẳng `wallet.Balance = 999999999;` hoặc trừ tiền mà không kiểm tra `Balance >= amount` $\rightarrow$ **vỡ nghiệp vụ và mất bảo mật**.
3. **`*Storage`, `*Service`, `*Manager`**:
   * Quản lý bảng dữ liệu gốc, kiểm tra ràng buộc (không cho tồn kho `< 0`, kiểm tra trùng ID) và đồng bộ Write-Through CSV, nên bắt buộc phải dùng `class` đóng gói.

---

### Câu trả lời ngắn gọn đúng bản chất để nói trước thầy:

> *"Dạ thưa thầy, tuy trong C++ `struct` và `class` chỉ khác nhau ở quyền mặc định, nhưng về bản chất thiết kế thì em phân tách rõ ràng:*
> * **Những chỗ chỉ là 'mắt xích cấu trúc' hoặc 'gói dữ liệu thuần' (`Node`, `HashNode`, `CartItem`, `OrderRecord`)** không có logic bảo mật nội bộ và cần lớp quản lý hoặc giao diện đọc trực tiếp `value`, `prev`, `next` cho gọn và đạt $O(1)$, nên em dùng `struct`.*
> * **Những chỗ giữ 'tài nguyên con trỏ nhạy cảm' hoặc 'quy tắc nghiệp vụ/bảo mật' (`Cart`, `HashTable`, `Account`, `Wallet`, `*Storage`)** cần khóa `private` để tránh code bên ngoài sửa bậy làm đứt danh sách liên kết, rò rỉ bộ nhớ hoặc sai số dư ví, nên em bắt buộc dùng `class` ạ."*

Bạn thấy cách tách "Viên gạch (`struct`)" vs "Cỗ máy (`class`)" này đã thông suốt bản chất chưa? Nếu thông rồi thì bạn thử tự trả lời tiếp câu nào trong danh sách 32 câu nhé!
