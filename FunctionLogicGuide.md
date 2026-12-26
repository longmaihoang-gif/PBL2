# TÀI LIỆU HƯỚNG DẪN LOGIC TỪNG HÀM TRONG DỰ ÁN PBL2
## HỆ THỐNG QUẢN LÝ CỬA HÀNG VÀ BÁN HÀNG (POS)
*(Tài liệu chuẩn bị vấn đáp học phần Lập trình Hướng đối tượng & Cấu trúc Dữ liệu)*

---

## 📌 I. MỤC TIÊU & CÁCH SỬ DỤNG TÀI LIỆU

Tài liệu này được biên soạn nhằm giải thích chi tiết, trực quan và dễ hiểu nhất về mặt thuật toán, luồng dữ liệu (Input/Output), các bước thực hiện và các câu hỏi giám khảo thường đặt ra cho **từng hàm** trong toàn bộ dự án.

> **Quy ước đọc hiểu thuật toán:**
> Mọi hàm trong dự án đều tuân theo nguyên tắc tuần tự 3 bước cơ bản:
> 1. **Kiểm tra hợp lệ đầu vào (Validation & Guard Clauses):** Bắt lỗi con trỏ `nullptr`, chuỗi rỗng, số âm... trước khi xử lý.
> 2. **Xử lý tính toán / Biến đổi dữ liệu (Core Logic):** Thực hiện nghiệp vụ chính.
> 3. **Cập nhật trạng thái / Trả về kết quả (State Update & Return):** Trả về `bool` hoặc dữ liệu kết quả, giải phóng tài nguyên nếu cần.

---

## 🏛️ II. TẦNG 1: MODULE XỬ LÝ DỮ LIỆU FILE (DATA MANAGER)
*Tập tin phụ trách: `Libraries/DataManager.h` và `Libraries/DataManager.cpp`*

Module này chịu trách nhiệm làm việc trực tiếp với đĩa cứng, chuyển đổi qua lại giữa định dạng tệp tin văn bản `.csv` và các đối tượng dữ liệu trong bộ nhớ RAM theo tiêu chuẩn RFC 4180.

---

### 1. Nhóm Hàm Cơ Sở Bóc Tách CSV (CSV Parsing Helpers)

#### 🔹 `vector<string> DataManager::ParseCSVLine(const string &line)`
- **Mục đích:** Tách một dòng văn bản thô từ file CSV thành danh sách các cột (`vector<string>`), xử lý an toàn trường hợp trong nội dung ô có chứa dấu phẩy `,` nằm giữa cặp ngoặc kép `""`.
- **Đầu vào:** `line` (chuỗi văn bản 1 dòng từ file CSV).
- **Đầu ra:** `vector<string>` chứa từng ô dữ liệu đã được tách sạch sẽ.
- **Thuật toán chi tiết:**
  1. Khởi tạo một chuỗi tạm `token` để chứa nội dung từng ô và một biến cờ `bool insideQuotes = false` để đánh dấu đang nằm trong dấu ngoặc kép.
  2. Dùng vòng lặp `for` duyệt qua từng ký tự `c` trong chuỗi:
     - Nếu gặp dấu ngoặc kép `"`: Nếu đang ở trong ngoặc kép và ký tự kế tiếp cũng là `"` (dấu kép lồng `""`) thì nối 1 dấu `"` vào `token` và nhảy qua ký tự kế (`i++`); ngược lại thì đảo trạng thái cờ `insideQuotes = !insideQuotes`.
     - Nếu gặp dấu phẩy `,` và `insideQuotes == false`: Nghĩa là đã kết thúc một ô, đẩy `token` vào `result` và xóa trắng `token` để đọc ô tiếp theo.
     - Các trường hợp ký tự khác (trừ `\r`): Nối ký tự `c` vào đuôi `token`.
  3. Sau khi kết thúc vòng lặp, đẩy ô cuối cùng `token` vào `result` và trả về kết quả.
- **Câu hỏi vấn đáp thường gặp:**
  - *Tại sao không dùng `stringstream` với `getline(ss, cell, ',')` cho ngắn?*
    -> `getline` theo dấu phẩy sẽ bị lỗi nếu tên sản phẩm hoặc địa chỉ có dấu phẩy bên trong (ví dụ: `"Sữa chua, vị dâu"` sẽ bị cắt đôi thành 2 cột sai lệch). Hàm tự viết này giải quyết triệt để vấn đề đó.

---

#### 🔹 `string DataManager::EscapeCSV(const string &text)`
- **Mục đích:** Chuẩn hóa một chuỗi trước khi ghi xuống file CSV. Nếu chuỗi có chứa dấu phẩy `,`, dấu ngoặc kép `"` hoặc ký tự xuống dòng `\n`, hàm sẽ bọc chuỗi trong cặp ngoặc kép và nhân đôi dấu ngoặc kép bên trong.
- **Đầu vào:** `text` (chuỗi văn bản cần ghi).
- **Đầu ra:** Chuỗi đã được định dạng an toàn cho file CSV.
- **Thuật toán:**
  1. Kiểm tra xem chuỗi có chứa ký tự đặc biệt (`,`, `"`, `\n`) hay không.
  2. Nếu không có: Trả về nguyên bản chuỗi ban đầu.
  3. Nếu có: Duyệt chuỗi, thay thế mỗi ký tự `"` thành `""`, sau đó bọc toàn bộ chuỗi lại bằng hai dấu ngoặc kép ở đầu và cuối: `\"` + chuỗi + `\"`.

---

#### 🔹 `bool DataManager::ReadCSV(const string &filePath, vector<vector<string>> &rows, bool skipHeader)`
- **Mục đích:** Đọc toàn bộ nội dung của một file CSV và lưu vào bảng chuỗi hai chiều (`vector<vector<string>>`).
- **Đầu vào:** Đường dẫn file `filePath`, tham chiếu bảng kết quả `rows`, cờ bỏ qua dòng tiêu đề `skipHeader`.
- **Đầu ra:** `true` nếu đọc thành công, `false` nếu không mở được file.
- **Thuật toán:**
  1. Mở file bằng `ifstream inFile(filePath)`. Kiểm tra `!inFile.is_open()` để dừng ngay nếu đường dẫn sai.
  2. Nếu `skipHeader == true`: Đọc bỏ qua dòng đầu tiên bằng `getline(inFile, line)`.
  3. Dùng vòng lặp `while (getline(inFile, line))` để đọc từng dòng.
  4. Bỏ qua các dòng trống. Với các dòng hợp lệ, gọi `ParseCSVLine(line)` rồi nhét mảng kết quả vào `rows`.
  5. Đóng file và trả về `true`.

---

#### 🔹 `bool DataManager::WriteCSV(const string &filePath, const string &header, const vector<vector<string>> &rows)`
- **Mục đích:** Ghi đè toàn bộ dữ liệu bảng chuỗi xuống file CSV trên ổ cứng.
- **Đầu vào:** Đường dẫn file `filePath`, dòng tiêu đề `header`, bảng dữ liệu `rows`.
- **Đầu ra:** `true` nếu ghi thành công, `false` nếu không mở được file để ghi.
- **Thuật toán:**
  1. Mở file bằng `ofstream outFile(filePath)`.
  2. Ghi dòng `header` lên đầu file nếu `header` không rỗng.
  3. Dùng 2 vòng lặp lồng nhau: Vòng lặp ngoài duyệt từng dòng, vòng lặp trong duyệt từng cột của dòng đó.
  4. Mỗi ô gọi qua `EscapeCSV` để bảo đảm chuẩn hóa, các ô cách nhau bằng dấu phẩy `,`, kết thúc mỗi dòng bằng dấu xuống dòng `\n`.
  5. Đóng file và trả về `true`.

---

#### 🔹 `bool DataManager::AppendCSVRow(const string &filePath, const vector<string> &row)`
- **Mục đích:** Ghi nối tiếp (Append) đúng một dòng mới vào cuối file CSV hiện tại mà không cần ghi lại toàn bộ file.
- **Đầu vào:** Đường dẫn file `filePath`, danh sách các cột của dòng cần ghi `row`.
- **Đầu ra:** `true` nếu ghi thành công, `false` nếu lỗi mở file.
- **Thuật toán:**
  1. Mở file ở chế độ ghi nối tiếp: `ofstream outFile(filePath, ios::app)`.
  2. Duyệt qua từng cột trong `row`, gọi `EscapeCSV` và ghi cách nhau bởi dấu phẩy.
  3. Đóng file và trả lời thành công.
- **Ý nghĩa thực tế:** Hàm này được sử dụng khi phát sinh một đơn hàng mới (`Orders.csv`), giúp hệ thống lưu ngay lập tức với chi phí I/O tối thiểu thay vì phải load toàn bộ file lên rồi ghi lại.

---

### 2. Nguyên Tắc Thiết Kế Tách Rời (Decoupled CSV Engine)
- **Kiến trúc thuần túy:** `DataManager` không còn phụ thuộc vào bất kỳ thực thể nghiệp vụ nào (`Account`, `ShopItem`, `OrderRecord`, hay `HashTable`). Lớp này đóng vai trò một thư viện bóc tách và ghi file CSV chuẩn độc lập (Generic CSV Engine).
- **Phân định trách nhiệm (Single Responsibility Principle - SRP):**
  - `DataManager`: Chuyên trách đọc, ghi, bóc tách chuỗi CSV theo chuẩn RFC 4180 và xử lý file I/O ở mức byte/string cơ sở.
  - `AccountStorage`: Tự chịu trách nhiệm chuyển đổi giữa các dòng CSV và đối tượng `Account` (chuyển đổi chuỗi thành `UID`, `Balance`, `Role`...).
  - `ProductStorage`: Tự chịu trách nhiệm phân tích đa hình giữa các dòng CSV và các con trỏ `FoodItem`, `ElectronicItem`.
  - `OrderStorage`: Tự quản lý cấu trúc bản ghi `OrderRecord` và chuyển đổi giữa danh sách đơn hàng với định dạng bảng CSV.

---

## 🏬 III. TẦNG 2: LỚP THỰC THỂ & KHO DỮ LIỆU RAM (DATA ACCESS LAYER)

Tầng 2 đóng vai trò quản lý dữ liệu trên RAM, cung cấp các hàm thêm, sửa, xóa, lấy dữ liệu nhanh chóng cho Tầng 3 và đồng bộ dữ liệu xuống Tầng 1.

---

### 1. Phân Cấp Thực Thể & Đa Hình (`Base.h`, `Item.h`, `Account.h`, `Trade.h`)

#### 🔹 Lớp Cơ Sở Trừu Tượng `Entity` (`Base.h`)
- `Entity(name)`: Constructor khởi tạo tên của thực thể.
- `virtual ~Entity()`: Destructor ảo. Bắt buộc phải có để khi hủy đối tượng con thông qua con trỏ cha `Entity*`, destructor của lớp con được gọi đầy đủ, không gây rò rỉ bộ nhớ.
- `virtual string GetInfo() const = 0;`: **Hàm thuần ảo (Pure Virtual Function)**. Biến `Entity` thành lớp trừu tượng, buộc mọi lớp con (`Account`, `ShopItem`, `Cart`) phải tự định nghĩa cách hiển thị thông tin đặc trưng của mình.

#### 🔹 Lớp Ví Tiền `Wallet` (`Trade.h`)
- `AddMoney(amount)`: Cộng thêm tiền vào ví khách hàng.
- `CostMoney(amount)`: Kiểm tra nếu số dư `Balance >= amount` thì trừ tiền và trả về `true`; nếu không đủ tiền thì giữ nguyên số dư và trả về `false`. Đảm bảo số dư ví không bao giờ bị âm.

#### 🔹 Lớp Tài Khoản `Account` (`Account.h`)
- `VerifyPassword(pwd)`: So sánh chuỗi mật khẩu người dùng nhập vào với mật khẩu lưu trong đối tượng.
- `GetInfo()`: Trả về chuỗi tổng quan: Mã định danh UID, Tên đăng nhập, Quyền hạn (Admin/User), và Số dư ví hiện tại.

#### 🔹 Phân Cấp Hàng Hóa: `ShopItem`, `FoodItem`, `ElectronicItem` (`Item.h`)
- `ShopItem::GetInfo()`: Trả về thông tin: Mã, Tên, Danh mục, Đơn giá, Tồn kho.
- `FoodItem::GetInfo()`: Ghi đè hàm của cha, bổ sung Ngày sản xuất và Hạn sử dụng.
- `ElectronicItem::GetInfo()`: Ghi đè hàm của cha, bổ sung Thời gian bảo hành và Công suất tiêu thụ.

---

### 2. Kho Lưu Trữ Tài Khoản: `AccountStorage` (`AccountStorage.h` / `.cpp`)
*Mô hình: Quản lý danh sách tài khoản bằng Bảng băm `HashTable<Account>` trên RAM kết hợp đồng bộ với `Accounts.csv`.*

- `LoadFromFile()`: Đọc file `Accounts.csv` qua `DataManager::ReadCSV` và nạp toàn bộ tài khoản vào Bảng băm.
- `SaveToFile()`: Trích xuất toàn bộ tài khoản từ Bảng băm qua `accountTable.GetAllValues()` và ghi xuống file `Accounts.csv` qua `DataManager::WriteCSV`.
- `AddAccount(acc)`: Kiểm tra tài khoản đã tồn tại qua `Exists(acc.getUsername())`. Nếu chưa, chèn vào Bảng băm và gọi `DataManager::AppendCSVRow` (Cơ chế **Write-Through** giúp dữ liệu lưu tức thì).
- `GetByUsername(username)`: Tra cứu con trỏ tài khoản trong Bảng băm với thời gian $O(1)$.
- `Exists(username)`: Kiểm tra sự tồn tại của tên đăng nhập trong hệ thống với thời gian $O(1)$.
- `UpdatePassword(username, newPassword)`: Đổi mật khẩu tài khoản và đồng bộ xuống file CSV qua `SaveToFile()`.
- `UpdateAccount(acc)`: Cập nhật toàn bộ thông tin tài khoản và đồng bộ xuống CSV.
- `RemoveAccount(username)`: Xóa tài khoản khỏi Bảng băm và đồng bộ xuống file CSV.
- `GetAllAccounts()`: Lấy toàn bộ danh sách tài khoản phục vụ hiển thị bảng quản trị.

---

### 3. Kho Lưu Trữ Hàng Hóa: `ProductStorage` (`ProductStorage.h` / `.cpp`)
*Mô hình: Quản lý con trỏ hàng hóa bằng `HashTable<ShopItem*>` trên RAM và đồng bộ với `Products.csv`.*

- `ProductStorage(filePath)`: Khởi tạo đường dẫn file và tự động nạp dữ liệu từ đĩa lên RAM.
- `~ProductStorage()`: Giải phóng toàn bộ bộ nhớ của các con trỏ `ShopItem*` bằng vòng lặp `delete` trước khi hủy đối tượng để chống rò rỉ bộ nhớ (Memory Leak).
- `LoadFromFile()`: Đọc `Products.csv` qua `DataManager::ReadCSV`, phân tích đa hình tạo `FoodItem` hoặc `ElectronicItem` và đưa vào Bảng băm.
- `SaveToFile()`: Duyệt Bảng băm, dùng `dynamic_cast` để trích xuất trường ngày tháng (Food) hoặc bảo hành/công suất (Electronics), ghi xuống CSV qua `DataManager::WriteCSV`.
- `AddProduct(item)`: Kiểm tra mã trùng lặp. Nếu chưa có, chèn vào Bảng băm và đồng bộ xuống file qua `SaveToFile()`.
- `GetByID(id)`: Tìm kiếm sản phẩm theo Mã sản phẩm trong Bảng băm với độ phức tạp trung bình $O(1)$.
- `UpdateProduct(item)`: Cập nhật thông tin giá bán, tồn kho, mô tả và các thuộc tính chuyên biệt, lưu xuống CSV.
- `UpdateQuantity(id, qty)`: Cập nhật số lượng tồn kho và lưu xuống CSV.
- `UpdatePrice(id, price)`: Cập nhật giá bán và lưu xuống CSV.
- `RemoveProduct(id)`: Xóa sản phẩm khỏi Bảng băm, giải phóng bộ nhớ `delete item` và đồng bộ xuống CSV.
- `GetAllProducts()`: Trích xuất toàn bộ danh sách con trỏ sản phẩm trên RAM.

---

### 4. Kho Lưu Trữ Đơn Hàng: `OrderStorage` (`OrderStorage.h` / `.cpp`)
*Mô hình: Quản lý danh sách các bản ghi hóa đơn bằng `vector<OrderRecord>`.*

- `LoadFromFile()`: Đọc `Orders.csv` qua `DataManager::ReadCSV` và nạp vào vector `orderList`.
- `SaveToFile()`: Ghi toàn bộ `orderList` xuống file `Orders.csv` qua `DataManager::WriteCSV`.
- `AddOrder(record)`: Thêm một đơn hàng mới vào cuối mảng vector RAM và gọi ngay `DataManager::AppendCSVRow` để nối thêm vào file `Orders.csv` (Write-Through).
- `GetOrderCount()`: Lấy tổng số lượng đơn hàng hiện có.
- `GetAllOrders()`: Trả về toàn bộ danh sách đơn hàng phục vụ thống kê báo cáo.
- `GetOrderByID(orderId)`: Duyệt tuần tự mảng để tìm hóa đơn theo mã đơn hàng.

---

## 💼 IV. TẦNG 3: DỊCH VỤ NGHIỆP VỤ & THUẬT TOÁN (BUSINESS LOGIC LAYER)

Tầng 3 chứa toàn bộ các quy tắc nghiệp vụ thực tế của siêu thị: Xác thực đăng nhập, thuật toán giỏ hàng, cơ chế Hoàn tác (Undo), quy trình thanh toán Checkout, và các thuật toán phân tích hàng hóa.

---

### 1. Dịch Vụ Xác Thực & Phân Quyền: `AuthManager` (`AuthManager.h` / `.cpp`)

#### 🔹 `AuthResult AuthManager::Login(const string& username, const string& password)`
- **Mục đích:** Xác thực danh tính người dùng khi đăng nhập vào hệ thống, trả về mã kết quả `AuthResult`.
- **Thuật toán:**
  1. Kiểm tra chuỗi rỗng: Nếu `username` hoặc `password` rỗng thì trả về `AUTH_ERR_EMPTY_INPUT`.
  2. Tra cứu tài khoản trong kho qua Bảng băm: `Account* acc = storage->GetByUsername(username)`. Độ phức tạp là $O(1)$.
  3. Nếu không tìm thấy: Trả về `AUTH_ERR_USER_NOT_FOUND`.
  4. Nếu tìm thấy: Gọi `acc->VerifyPassword(password)`.
  5. Nếu mật khẩu không đúng: Trả về `AUTH_ERR_WRONG_PASSWORD`.
  6. Nếu mật khẩu trùng khớp: Lưu địa chỉ vào con trỏ phiên làm việc `currentAccount = acc` và trả về `AUTH_SUCCESS`.

#### 🔹 `void AuthManager::Logout()`
- **Mục đích:** Đăng xuất khỏi hệ thống.
- **Thuật toán:** Đặt lại con trỏ `currentAccount = nullptr`.

#### 🔹 `AuthResult AuthManager::Register(...)`
- **Mục đích:** Đăng ký tài khoản khách hàng mới.
- **Thuật toán:** Kiểm tra đầu vào rỗng (`AUTH_ERR_EMPTY_INPUT`), kiểm tra tài khoản đã tồn tại qua `storage->Exists(username)` (`AUTH_ERR_USER_ALREADY_EXISTS`); nếu hợp lệ, tạo đối tượng `Account` mới và gọi `storage->AddAccount(newAcc)`.

#### 🔹 `AuthResult AuthManager::ChangePassword(const string& oldPassword, const string& newPassword)`
- **Mục đích:** Đổi mật khẩu tài khoản đang đăng nhập.
- **Thuật toán:** Kiểm tra đang đăng nhập, xác thực lại `oldPassword`. Nếu đúng, gọi `storage->UpdatePassword(currentAccount->getUsername(), newPassword)`.

---

### 2. Dịch Vụ Thuật Toán Hàng Hóa: `ProductService` (`ProductService.h` / `.cpp`)

#### 🔹 `vector<ShopItem*> ProductService::SearchByName(const string& keyword)`
- **Mục đích:** Tìm kiếm các sản phẩm có tên chứa từ khóa `keyword` (không phân biệt chữ hoa, chữ thường).
- **Thuật toán:**
  1. Lấy toàn bộ danh sách sản phẩm từ `storage->GetAllProducts()`.
  2. Chuyển đổi từ khóa tìm kiếm sang chữ thường (lowercase) bằng vòng lặp ký tự.
  3. Duyệt từng sản phẩm trong danh sách:
     - Chuyển tên sản phẩm sang chữ thường.
     - Dùng hàm `name.find(lowerKeyword) != string::npos` để kiểm tra chuỗi con.
     - Nếu tìm thấy, đẩy sản phẩm vào mảng kết quả.
  4. Trả về mảng các sản phẩm khớp với từ khóa.

#### 🔹 `vector<ShopItem*> ProductService::GetLowStockProducts(int threshold)`
- **Mục đích:** Thuật toán lọc các mặt hàng sắp hết hàng (tồn kho dưới mức cảnh báo `threshold`, mặc định là `< 5`) để quản lý nhập thêm hàng.
- **Thuật toán:** Duyệt qua toàn bộ sản phẩm, so sánh điều kiện `item->QuantityRemaining < threshold` và gom vào mảng kết quả.

#### 🔹 `vector<FoodItem*> ProductService::GetExpiringFoodProducts(const string& targetDateStr)`
- **Mục đích:** Thuật toán cảnh báo thực phẩm đã hết hạn hoặc sắp hết hạn so với mốc ngày chỉ định.
- **Thuật toán:**
  1. Duyệt toàn bộ danh mục sản phẩm.
  2. Dùng `dynamic_cast<FoodItem*>(item)` để lọc ra các sản phẩm thuộc nhóm Thực phẩm.
  3. Với mỗi thực phẩm, gọi hàm kiểm tra ngày: `IsDateExpiredOrNear(food->ExpiryDate, targetDateStr)`.
  4. Gom các mặt hàng vi phạm vào danh sách cảnh báo.

#### 🔹 `bool ProductService::IsDateExpiredOrNear(const string& expiryDate, const string& alertDate)`
- **Mục đích:** Kiểm tra một chuỗi ngày hạn sử dụng (định dạng chuẩn `YYYY-MM-DD`) đã đến hoặc quá mốc ngày cảnh báo `alertDate` hay chưa.
- **Thuật toán:** Kiểm tra định dạng `YYYY-MM-DD` an toàn (tránh crash nếu chuỗi là `"-"`), sau đó do định dạng năm-tháng-ngày có thứ tự từ điển trùng khớp thứ tự thời gian nên chỉ cần so sánh chuỗi trực tiếp: `expiryDate <= alertDate`.

---

### 3. Dịch Vụ Giỏ Hàng & Cơ Chế Hoàn Tác: `Cart` (`Cart.h` / `.cpp`)
*Mô hình dữ liệu: Sử dụng Danh sách liên kết đôi thủ công `Node<CartItem>`.*

#### 🔹 `bool Cart::AddItem(ShopItem* product, int quantity)`
- **Mục đích:** Thêm sản phẩm vào giỏ hàng với cơ chế **Giữ hàng tạm thời (Soft Reservation)**.
- **Thuật toán:**
  1. Kiểm tra tính hợp lệ: `product != nullptr` và `quantity > 0`.
  2. Kiểm tra tồn kho: Nếu `product->QuantityRemaining < quantity` thì từ chối (trả về `false`).
  3. **Trừ tạm thời tồn kho:** `product->QuantityRemaining -= quantity`. Điều này đảm bảo các khách hàng khác không thể mua tranh món hàng này khi đang nằm trong giỏ.
  4. Tạo một `CartItem` chứa thông tin sản phẩm và số lượng.
  5. Cấp phát `new Node<CartItem>(item)` và chèn vào đuôi danh sách liên kết đôi (`tail`).
  6. Tăng biến đếm tổng món `totalItems++` và trả về `true`.

#### 🔹 `bool Cart::Undo(HashTable<ShopItem*> &productTable, CartItem &undoneItem)`
- **Mục đích:** **Hoàn tác thao tác thêm hàng gần nhất theo nguyên lý LIFO (Last-In, First-Out)**.
- **Thuật toán:**
  1. Kiểm tra giỏ hàng có rỗng không (`head == nullptr`). Nếu rỗng trả về `false`.
  2. Lấy dữ liệu của node ở cuối danh sách: `undoneItem = tail->value`.
  3. **Hoàn trả tồn kho:** Tra cứu sản phẩm trong Bảng băm theo mã `undoneItem.ProductID`, cộng trả lại số lượng: `product->QuantityRemaining += undoneItem.Quantity`.
  4. Cắt tỉa node ở đuôi danh sách:
     - Lưu tạm con trỏ `Node<CartItem>* toDelete = tail`.
     - Cập nhật đuôi mới: `tail = tail->prev`.
     - Gọi `toDelete->Remove()` và `delete toDelete` để giải phóng bộ nhớ.
     - Nếu danh sách đã hết phần tử: Đặt lại `head = nullptr`.
  5. Giảm `totalItems--` và trả về `true`.
- **Câu hỏi vấn đáp mấu chốt:**
  - *Tại sao lại dùng Danh sách liên kết đôi cho Giỏ hàng thay vì `vector`?*
    -> Vì tính năng Hoàn tác (Undo) cần thao tác lấy phần tử cuối và xóa phần tử cuối liên tục với độ phức tạp $O(1)$. Danh sách liên kết đôi với con trỏ `tail` cho phép ngắt kết nối và giải phóng bộ nhớ ngay tại chỗ mà không cần dồn các phần tử như mảng động.

#### 🔹 `void Cart::Clear(HashTable<ShopItem*> *productTableToRestore)`
- **Mục đích:** Xóa sạch toàn bộ giỏ hàng và giải phóng toàn bộ các node trong danh sách liên kết đôi.
- **Thuật toán:**
  1. Duyệt từ `head` đến cuối danh sách bằng vòng lặp `while (curr != nullptr)`.
  2. Lưu con trỏ kế tiếp: `nextNode = curr->next`.
  3. Nếu tham số `productTableToRestore != nullptr` (nghĩa là khách hủy giỏ hàng không mua nữa): Hoàn trả lại số lượng tồn kho vào Bảng băm.
  4. Nếu tham số là `nullptr` (trường hợp khách đã thanh toán tiền thành công): Không hoàn trả kho, vì hàng đã được mua đứt.
  5. Gọi `delete curr` để thu hồi bộ nhớ từng node.
  6. Đặt lại `head = nullptr`, `tail = nullptr`, `totalItems = 0`.

#### 🔹 `bool Cart::ExportReceiptTXT(...)`
- **Mục đích:** Xuất hóa đơn bán lẻ dạng phiếu in nhiệt định dạng `.txt` vào thư mục `Invoices/`.
- **Thuật toán:** Mở luồng ghi `ofstream outFile(filePath)`, sử dụng thư viện `<iomanip>` với các hàm `setw`, `left`, `right` để căn lề ngay ngắn từng cột: Tên món, Số lượng, Đơn giá, Thành tiền; cuối cùng in tổng tiền thanh toán và lời cảm ơn.

---

### 4. Dịch Vụ Điều Phối Thanh Toán: `OrderManager` (`OrderManager.h` / `.cpp`)

#### 🔹 `bool OrderManager::Checkout(Cart& cart, Account& customer, const string& cashierName, ...)`
- **Mục đích:** Thực hiện toàn bộ quy trình thanh toán hóa đơn an toàn theo chuẩn giao dịch (Transaction).
- **Thuật toán 4 bước chi tiết:**
  1. **Bước 1 (Kiểm tra):** Nếu giỏ hàng rỗng (`cart.IsEmpty()`) hoặc tổng tiền $\le 0$, trả về `false`.
  2. **Bước 2 (Trừ tiền ví):** Gọi `customer.costBalance(totalAmount)`. Nếu ví không đủ tiền, lập tức dừng lại trả về `false`, không trừ tiền và không tạo đơn hàng. Nếu đủ tiền, số dư ví tự động giảm và gọi `accountStorage->UpdateAccount(customer)` để đồng bộ số dư mới xuống đĩa.
  3. **Bước 3 (Ghi nhận đơn hàng & Xuất hóa đơn):**
     - Sinh mã đơn hàng tự động tăng dần: `GenerateOrderID()` (ví dụ: `ORD1001`).
     - Lấy thời gian thực tế: `GetCurrentDateTime()`.
     - Tạo bản ghi `OrderRecord` và lưu vào Tầng 2 bằng `orderStorage->AddOrder(newOrder)` (tự động ghi thêm 1 dòng vào `Orders.csv`).
     - Xuất phiếu in nhiệt ra file `.txt` trong thư mục `Invoices/` qua `cart.ExportReceiptTXT(...)`.
  4. **Bước 4 (Dọn dẹp giỏ hàng):** Gọi `cart.Clear(nullptr)`. Truyền `nullptr` để **không hoàn trả tồn kho**, vì hàng hóa đã được thanh toán hoàn tất.
  5. Trả về `true` báo hiệu giao dịch thành công.

#### 🔹 `unsigned long long OrderManager::GetTotalRevenue() const`
- **Mục đích:** Thống kê tổng doanh thu của tất cả các đơn hàng từ trước đến nay.
- **Thuật toán:** Lấy danh sách đơn hàng từ `orderStorage->GetAllOrders()`, chạy vòng lặp `for` cộng dồn trường `TotalAmount` của từng đơn hàng.

#### 🔹 `vector<OrderRecord> OrderManager::FilterByDate(fromDate, toDate)` / `FilterByCustomer(uid)`
- **Mục đích:** Lọc danh sách lịch sử đơn hàng theo khoảng ngày giao dịch (sử dụng hàm phụ trợ nội bộ `OrderManager::IsDateInRange`) hoặc theo mã định danh của khách hàng (`UID`) để phục vụ tra cứu trên giao diện quản trị.

---

## 🖥️ V. TẦNG 4: GIAO DIỆN ĐỒ HỌA TRỰC QUAN (`src/UI.cpp`)

Tập tin `src/UI.cpp` sử dụng thư viện đồ họa Dear ImGui kết hợp GLFW/OpenGL3 để cung cấp giao diện trực quan 100%, chia thành 3 màn hình chính:

1. **Màn hình Đăng nhập & Đăng ký (`RenderLoginScreen`):** Điều phối xác thực qua `AuthManager`, phân quyền chuyển sang màn hình Admin hoặc Khách hàng.
2. **Màn hình Bán lẻ & Giỏ hàng (`RenderUserScreen`):** Cho phép khách hàng tìm kiếm, lọc sản phẩm, nhặt hàng vào giỏ (Soft Reservation), Hoàn tác (Undo) LIFO bằng Danh sách liên kết đôi, nạp tiền ví và thanh toán `Checkout` xuất phiếu in nhiệt `.txt`.
3. **Màn hình Quản trị viên (`RenderAdminScreen`):** Cung cấp 4 thẻ chức năng:
   - Quản lý kho hàng (CRUD, sửa giá, tồn kho tức thì).
   - Cảnh báo hàng tồn kho thấp và thực phẩm cận date / quá hạn (`ProductService`).
   - Thống kê doanh thu, lọc lịch sử đơn hàng theo khoảng ngày và theo khách (`OrderManager`).
   - Quản lý tài khoản, phân quyền, cấp thêm số dư ví (`AccountStorage`).

---

## 🎯 VI. BẢNG TỔNG KẾT BÍ KÍP VẤN ĐÁP THEO CHỦ ĐỀ

| Chủ Đề Thầy Cô Hay Hỏi | Vị Trí Code Minh Chứng | Câu Trả Lời Ngắn Gọn Ăn Điểm Tuyệt Đối |
| :--- | :--- | :--- |
| **Tính Đa Hình (Polymorphism)** | `Libraries/Base.h` & `Libraries/Item.h` | Lớp `Entity` có hàm thuần ảo `virtual string GetInfo() const = 0;`. Các lớp con `Account`, `ShopItem`, `FoodItem`, `ElectronicItem` ghi đè hàm này để tự xuất thông tin đặc thù. Khi duyệt mảng con trỏ cha `Entity*`, chương trình tự động gọi đúng hàm của lớp con lúc chạy. |
| **Cơ Chế Bóc Tách CSV** | `Libraries/DataManager.cpp` (`ParseCSVLine`) | Tách cột thủ công bằng vòng lặp ký tự kết hợp cờ `insideQuotes` theo chuẩn RFC 4180, xử lý an toàn dữ liệu có chứa dấu phẩy lồng trong dấu ngoặc kép. |
| **Cơ Chế dynamic_cast** | `Libraries/ProductStorage.cpp` (`SaveToFile`) | Sử dụng `dynamic_cast` để kiểm tra kiểu thực tế của đối tượng con trỏ cha `ShopItem*` lúc chạy trên RAM, từ đó xuất đúng Hạn sử dụng (FoodItem) hoặc Thời hạn bảo hành / Công suất (ElectronicItem) khi ghi xuống file `Products.csv`. |
| **Cơ Chế Hoàn Tác (Undo)** | `Libraries/Cart.cpp` (`Undo`) | Áp dụng nguyên lý LIFO (vào sau ra trước) trên Danh sách liên kết đôi. Khi Undo, lấy node ở `tail`, hoàn trả lại số lượng tồn kho vào Bảng băm, rồi ngắt kết nối và giải phóng bộ nhớ của node đó với chi phí $O(1)$. |
| **Kiến Trúc Phân Tầng** | Cấu trúc thư mục dự án | Hệ thống phân tách độc lập trên nền Tầng thực thể & CTDL (`Base.h`, `Item.h`, `HashTable.h`, `DLinkedList.h`): Tầng CSV (`DataManager`) $\rightarrow$ Tầng Repository RAM (`*Storage`) $\rightarrow$ Tầng Nghiệp vụ (`*Service`/`*Manager`/`Cart`) $\rightarrow$ Tầng Giao diện (`UI.cpp`), giúp mã nguồn dễ bảo trì, cô lập lỗi và không bị phụ thuộc vòng. |

