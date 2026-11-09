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
  1. Khởi tạo một chuỗi tạm `cell` để chứa nội dung từng ô và một biến cờ `bool inQuotes = false` để đánh dấu đang nằm trong dấu ngoặc kép.
  2. Dùng vòng lặp `for` duyệt qua từng ký tự `c` trong chuỗi:
     - Nếu gặp dấu ngoặc kép `"`: Đảo trạng thái cờ `inQuotes = !inQuotes` (nếu có dấu kép lồng `""`, coi là 1 ký tự ngoặc kép).
     - Nếu gặp dấu phẩy `,` và `inQuotes == false`: Nghĩa là đã kết thúc một ô, đẩy `cell` vào vector kết quả và xóa trắng `cell` để đọc ô tiếp theo.
     - Các trường hợp ký tự khác: Nối ký tự `c` vào đuôi `cell`.
  3. Sau khi kết thúc vòng lặp, đẩy ô cuối cùng `cell` vào vector và trả về kết quả.
- **Câu hỏi vấn đáp thường gặp:**
  - *Tại sao không dùng `stringstream` với `getline(ss, cell, ',')` cho ngắn?*
    -> `getline` theo dấu phẩy sẽ bị lỗi nếu tên sản phẩm hoặc địa chỉ có dấu phẩy bên trong (ví dụ: `"Sữa chua, vị dâu"` sẽ bị cắt đôi thành 2 cột sai lệch). Hàm tự viết này giải quyết triệt để vấn đề đó.

---

#### 🔹 `string DataManager::EscapeCSV(const string &field)`
- **Mục đích:** Chuẩn hóa một chuỗi trước khi ghi xuống file CSV. Nếu chuỗi có chứa dấu phẩy `,`, dấu ngoặc kép `"` hoặc ký tự xuống dòng `\n`, hàm sẽ bọc chuỗi trong cặp ngoặc kép và nhân đôi dấu ngoặc kép bên trong.
- **Đầu vào:** `field` (chuỗi văn bản cần ghi).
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

### 2. Nhóm Hàm Đọc/Ghi Dữ Liệu Thực Thể Nghiệp Vụ

#### 🔹 `bool DataManager::LoadAccounts(const string &filePath, vector<Account> &accountList)`
- **Mục đích:** Nạp danh sách tài khoản từ `Accounts.csv` vào một mảng `vector<Account>`.
- **Thuật toán:**
  1. Gọi `ReadCSV` để lấy dữ liệu dạng bảng chuỗi.
  2. Xóa sạch `accountList` cũ.
  3. Duyệt từng dòng: Ép kiểu cột UID sang số nguyên bằng `stoll`, ép cột Số dư ví bằng `stoull`, ép cột Quyền hạn (`Role`) từ số nguyên `stoi`.
  4. Khởi tạo đối tượng `Account` thông qua Constructor có sẵn UID và đẩy vào `accountList`.

---

#### 🔹 `bool DataManager::SaveAccounts(const string &filePath, const vector<Account> &accountList)`
- **Mục đích:** Lưu danh sách tài khoản từ bộ nhớ RAM xuống file `Accounts.csv`.
- **Thuật toán:**
  1. Thiết lập chuỗi tiêu đề `header = "UID,Username,Password,FullName,Role,Balance"`.
  2. Duyệt qua từng phần tử trong `accountList`, chuyển đổi các trường dữ liệu sang chuỗi (`to_string(acc.getUID())`, `to_string(acc.getBalance())`...) và gom thành một dòng.
  3. Gọi `WriteCSV` để ghi xuống đĩa cứng.

---

#### 🔹 `bool DataManager::LoadAccountsToTable(const string &filePath, HashTable<Account> &accountTable, vector<Account> &accountList)`
- **Mục đích:** Đọc dữ liệu tài khoản từ file và nạp trực tiếp vào Bảng băm `HashTable` để phục vụ tra cứu $O(1)$ theo `Username`.
- **Thuật toán:**
  1. Gọi `LoadAccounts` để lấy danh sách vào `accountList`.
  2. Duyệt qua từng phần tử trong mảng: Gọi `accountTable.Insert(acc.getUsername(), acc)`.

---

#### 🔹 `bool DataManager::LoadProducts(const string &filePath, vector<ShopItem*> &productList)`
- **Mục đích:** Đọc danh mục hàng hóa từ file `Products.csv`, khởi tạo động các đối tượng con tương ứng theo Tính Đa Hình (`FoodItem` hoặc `ElectronicItem`).
- **Thuật toán:**
  1. Giải phóng bộ nhớ động cũ: Duyệt mảng `productList`, gọi `delete productList[i]` để tránh rò rỉ bộ nhớ, sau đó `productList.clear()`.
  2. Đọc file qua `ReadCSV`.
  3. Duyệt từng dòng và bóc tách 10 cột dữ liệu (`id`, `name`, `category`, `price`, `qty`, `desc`, `nsx`, `hsd`, `warranty`, `power`) bằng `stoi` và `stoll`.
  4. **Cấp phát đa hình (Polymorphic Allocation):**
     - Nếu `category == "Food"`: Gọi `new FoodItem(...)`.
     - Nếu `category == "Electronics"`: Gọi `new ElectronicItem(...)`.
     - Ngược lại: Gọi `new ShopItem(...)`.
  5. Đẩy con trỏ vừa tạo vào `productList`.

---

#### 🔹 `bool DataManager::SaveProducts(const string &filePath, const vector<ShopItem*> &productList)`
- **Mục đích:** Duyệt danh sách con trỏ `ShopItem*`, nhận diện đúng loại đối tượng để lưu đầy đủ các thuộc tính mở rộng xuống file `Products.csv`.
- **Thuật toán:**
  1. Thiết lập dòng tiêu đề 10 cột: `ProductID,ProductName,Category,Price,Quantity,Description,ManufactureDate,ExpiryDate,WarrantyMonths,PowerWatts`.
  2. Duyệt từng con trỏ `ShopItem* item`:
     - Ghi các trường cơ bản: Mã, Tên, Loại, Giá, Tồn kho, Mô tả.
     - **Kiểm tra kiểu an toàn lúc chạy (RTTI) bằng `dynamic_cast`:**
       * Ép thử: `const FoodItem* food = dynamic_cast<const FoodItem*>(item);`
         -> Nếu khác `nullptr`: Lấy `ManufactureDate` và `ExpiryDate`, điền `0` cho bảo hành và công suất.
       * Ép thử: `const ElectronicItem* elec = dynamic_cast<const ElectronicItem*>(item);`
         -> Nếu khác `nullptr`: Điền `-` cho ngày tháng, lấy `WarrantyMonths` và `PowerWatts`.
  3. Gọi `WriteCSV` để ghi toàn bộ xuống đĩa cứng.

---

#### 🔹 `bool DataManager::LoadProductsToTable(const string &filePath, HashTable<ShopItem*> &productTable, vector<ShopItem*> &productList)`
- **Mục đích:** Đọc file sản phẩm và đưa con trỏ vào Bảng băm để tra cứu theo mã sản phẩm `ProductID` với thời gian trung bình $O(1)$.
- **Thuật toán:**
  1. Gọi `LoadProducts` để nạp dữ liệu và cấp phát con trỏ vào `productList`.
  2. Duyệt từng phần tử: `productTable.Insert(productList[i]->ProductID, productList[i])`.

---

#### 🔹 `bool DataManager::LoadOrders(...)` / `SaveOrders(...)` / `AppendOrder(...)`
- **Mục đích:** Đọc và lưu trữ lịch sử các hóa đơn giao dịch (`OrderRecord`) gồm: Mã đơn hàng, UID khách, Tên khách, Ngày giờ, Tổng tiền, và Tóm tắt các món hàng.
- **Điểm lưu ý:** Khi thanh toán xong một đơn hàng, hệ thống gọi `AppendOrder` để nối thêm 1 dòng vào `Orders.csv`, bảo đảm dữ liệu luôn bền vững ngay cả khi chương trình tắt đột ngột.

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
- `addBalance(amount)`: Cộng thêm tiền vào ví khách hàng.
- `costBalance(cost)`: Kiểm tra nếu số dư `Balance >= cost` thì trừ tiền và trả về `true`; nếu không đủ tiền thì giữ nguyên số dư và trả về `false`. Đảm bảo số dư ví không bao giờ bị âm.

#### 🔹 Lớp Tài Khoản `Account` (`Account.h`)
- `VerifyPassword(pwd)`: So sánh chuỗi mật khẩu người dùng nhập vào với mật khẩu lưu trong đối tượng.
- `GetInfo()`: Trả về chuỗi tổng quan: Mã định danh UID, Tên đăng nhập, Quyền hạn (Admin/User), và Số dư ví hiện tại.

#### 🔹 Phân Cấp Hàng Hóa: `ShopItem`, `FoodItem`, `ElectronicItem` (`Item.h`)
- `ShopItem::GetInfo()`: Trả về thông tin: Mã, Tên, Danh mục, Đơn giá, Tồn kho.
- `FoodItem::GetInfo()`: Ghi đè hàm của cha, bổ sung Ngày sản xuất và Hạn sử dụng.
- `ElectronicItem::GetInfo()`: Ghi đè hàm của cha, bổ sung Thời gian bảo hành và Công suất tiêu thụ.

---

### 2. Kho Lưu Trữ Tài Khoản: `AccountStorage` (`AccountStorage.h` / `.cpp`)
*Mô hình: Quản lý danh sách tài khoản bằng Bảng băm `HashTable<Account>` kết hợp mảng đồng bộ `vector<Account>`.*

- `LoadFromFile()`: Đọc file `Accounts.csv` và đưa toàn bộ tài khoản vào Bảng băm.
- `SaveToFile()`: Ghi ngược dữ liệu hiện tại từ RAM xuống file `Accounts.csv`.
- `AddAccount(acc)`: Kiểm tra tài khoản đã tồn tại qua `GetAccount(acc.getUsername())`. Nếu chưa, chèn vào Bảng băm, thêm vào vector và gọi `SaveToFile()` (Cơ chế **Write-Through** giúp dữ liệu lưu tức thì).
- `GetAccount(username)`: Tra cứu con trỏ tài khoản trong Bảng băm với thời gian $O(1)$.
- `GetAccountByUID(uid)`: Duyệt tuần tự mảng vector để tìm tài khoản có `UID` khớp (dùng khi hiển thị lịch sử đơn hàng từ UID).
- `UpdateAccount(acc)`: Tìm tài khoản trong Bảng băm và cập nhật mật khẩu, họ tên, số dư.
- `DeleteAccount(username)`: Xóa tài khoản khỏi Bảng băm và mảng vector, đồng bộ xuống file.

---

### 3. Kho Lưu Trữ Hàng Hóa: `ProductStorage` (`ProductStorage.h` / `.cpp`)
*Mô hình: Quản lý con trỏ hàng hóa bằng `HashTable<ShopItem*>` và `vector<ShopItem*>`.*

- `ProductStorage(filePath)`: Khởi tạo đường dẫn file và tự động nạp dữ liệu từ đĩa lên RAM.
- `~ProductStorage()`: Giải phóng toàn bộ bộ nhớ của các con trỏ `ShopItem*` bằng vòng lặp `delete` trước khi hủy đối tượng.
- `AddProduct(item)`: Kiểm tra mã trùng lặp. Nếu chưa có, chèn vào Bảng băm và ghi xuống file.
- `GetByID(id)`: Tìm kiếm sản phẩm theo Mã sản phẩm trong Bảng băm với độ phức tạp trung bình $O(1)$.
- `UpdateProduct(item)`: Cập nhật thông tin giá bán, tồn kho... và lưu xuống CSV.
- `DeleteProduct(id)`: Xóa sản phẩm khỏi Bảng băm, giải phóng bộ nhớ `delete item` và đồng bộ xuống CSV.

---

### 4. Kho Lưu Trữ Đơn Hàng: `OrderStorage` (`OrderStorage.h` / `.cpp`)
*Mô hình: Quản lý danh sách các bản ghi hóa đơn bằng `vector<OrderRecord>`.*

- `AddOrder(record)`: Thêm một đơn hàng mới vào cuối mảng vector RAM và gọi ngay `DataManager::AppendOrder` để nối thêm vào file `Orders.csv`.
- `GetAllOrders()`: Trả về toàn bộ danh sách đơn hàng phục vụ thống kê báo cáo.
- `GetOrderByID(orderId)`: Duyệt tuần tự mảng để tìm hóa đơn theo mã đơn hàng.
- `GetOrdersByCustomer(uid)`: Lọc ra tất cả các đơn hàng thuộc về một khách hàng cụ thể.

---

## 💼 IV. TẦNG 3: DỊCH VỤ NGHIỆP VỤ & THUẬT TOÁN (BUSINESS LOGIC LAYER)

Tầng 3 chứa toàn bộ các quy tắc nghiệp vụ thực tế của siêu thị: Xác thực đăng nhập, thuật toán giỏ hàng, cơ chế Hoàn tác (Undo), quy trình thanh toán Checkout, và các thuật toán phân tích hàng hóa.

---

### 1. Dịch Vụ Xác Thực & Phân Quyền: `AuthManager` (`AuthManager.h` / `.cpp`)

#### 🔹 `bool AuthManager::Login(const string& username, const string& password)`
- **Mục đích:** Xác thực danh tính người dùng khi đăng nhập vào hệ thống.
- **Thuật toán:**
  1. Kiểm tra chuỗi rỗng: Nếu `username` hoặc `password` rỗng thì trả về `false`.
  2. Tra cứu tài khoản trong kho qua Bảng băm: `Account* acc = accountStorage->GetAccount(username)`. Độ phức tạp là $O(1)$.
  3. Nếu không tìm thấy: Trả về `false`.
  4. Nếu tìm thấy: Gọi `acc->VerifyPassword(password)`.
  5. Nếu mật khẩu trùng khớp: Lưu địa chỉ vào con trỏ phiên làm việc `currentUser = acc` và trả về `true`.

#### 🔹 `void AuthManager::Logout()`
- **Mục đích:** Đăng xuất khỏi hệ thống.
- **Thuật toán:** Đặt lại con trỏ `currentUser = nullptr`.

#### 🔹 `bool AuthManager::Register(...)`
- **Mục đích:** Đăng ký tài khoản khách hàng mới.
- **Thuật toán:** Kiểm tra tài khoản đã tồn tại chưa; nếu chưa, tạo đối tượng `Account` mới với quyền `Role::User` và gọi `accountStorage->AddAccount(newAcc)`.

#### 🔹 `bool AuthManager::ChangePassword(const string& oldPassword, const string& newPassword)`
- **Mục đích:** Đổi mật khẩu tài khoản đang đăng nhập.
- **Thuật toán:** Xác thực lại `oldPassword`. Nếu đúng, gán mật khẩu mới `currentUser->SetPassword(newPassword)` và gọi `accountStorage->UpdateAccount(*currentUser)`.

---

### 2. Dịch Vụ Thuật Toán Hàng Hóa: `ProductService` (`ProductService.h` / `.cpp`)

#### 🔹 `vector<ShopItem*> ProductService::SearchByName(const string& keyword)`
- **Mục đích:** Tìm kiếm các sản phẩm có tên chứa từ khóa `keyword` (không phân biệt chữ hoa, chữ thường).
- **Thuật toán:**
  1. Lấy toàn bộ danh sách sản phẩm từ `productStorage->GetAllProducts()`.
  2. Chuyển đổi từ khóa tìm kiếm sang chữ thường (lowercase) bằng vòng lặp ký tự.
  3. Duyệt từng sản phẩm trong danh sách:
     - Chuyển tên sản phẩm sang chữ thường.
     - Dùng hàm `name.find(lowerKeyword) != string::npos` để kiểm tra chuỗi con.
     - Nếu tìm thấy, đẩy sản phẩm vào mảng kết quả.
  4. Trả về mảng các sản phẩm khớp với từ khóa.

#### 🔹 `vector<ShopItem*> ProductService::GetLowStockProducts(int threshold)`
- **Mục đích:** Thuật toán lọc các mặt hàng sắp hết hàng (tồn kho dưới mức cảnh báo `threshold`, mặc định là 5) để quản lý nhập thêm hàng.
- **Thuật toán:** Duyệt qua toàn bộ sản phẩm, so sánh điều kiện `item->QuantityRemaining <= threshold` và gom vào mảng kết quả.

#### 🔹 `vector<FoodItem*> ProductService::GetExpiringFoodProducts(const string& targetDateStr)`
- **Mục đích:** Thuật toán cảnh báo thực phẩm đã hết hạn hoặc sắp hết hạn so với mốc ngày chỉ định.
- **Thuật toán:**
  1. Duyệt toàn bộ danh mục sản phẩm.
  2. Dùng `dynamic_cast<FoodItem*>(item)` để lọc ra các sản phẩm thuộc nhóm Thực phẩm.
  3. Với mỗi thực phẩm, gọi hàm kiểm tra ngày: `IsDateExpiredOrNear(food->ExpiryDate, targetDateStr)`.
  4. Gom các mặt hàng vi phạm vào danh sách cảnh báo.

#### 🔹 `bool ProductService::IsDateInRange(const string& dateStr, const string& fromDate, const string& toDate)`
- **Mục đích:** Kiểm tra một chuỗi ngày (định dạng chuẩn `YYYY-MM-DD`) có nằm trong khoảng thời gian từ `fromDate` đến `toDate` hay không.
- **Thuật toán:** Do định dạng ngày được chuẩn hóa dạng năm-tháng-ngày (`YYYY-MM-DD`), thứ tự bảng chữ cái trùng khớp hoàn toàn với thứ tự thời gian. Thuật toán chỉ cần so sánh chuỗi trực tiếp: `dateStr >= fromDate && dateStr <= toDate`.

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

#### 🔹 `void Cart::ExportReceiptTXT(...)`
- **Mục đích:** Xuất hóa đơn bán lẻ dạng phiếu in nhiệt định dạng `.txt` vào thư mục `Invoices/`.
- **Thuật toán:** Mở luồng ghi `ofstream outFile(filePath)`, sử dụng thư viện `<iomanip>` với các hàm `setw`, `left`, `right` để căn lề ngay ngắn từng cột: Tên món, Số lượng, Đơn giá, Thành tiền; cuối cùng in tổng tiền thanh toán và lời cảm ơn.

---

### 4. Dịch Vụ Điều Phối Thanh Toán: `OrderManager` (`OrderManager.h` / `.cpp`)

#### 🔹 `bool OrderManager::Checkout(Cart& cart, Account& customer, const string& cashierName, ...)`
- **Mục đích:** Thực hiện toàn bộ quy trình thanh toán hóa đơn an toàn theo chuẩn giao dịch (Transaction).
- **Thuật toán 4 bước chi tiết:**
  1. **Bước 1 (Kiểm tra):** Nếu giỏ hàng rỗng (`cart.IsEmpty()`) hoặc tổng tiền $\le 0$, trả về `false`.
  2. **Bước 2 (Trừ tiền ví):** Gọi `customer.costBalance(totalAmount)`. Nếu ví không đủ tiền, lập tức dừng lại trả về `false`, không trừ tiền và không tạo đơn hàng. Nếu đủ tiền, số dư ví tự động giảm và gọi `accountStorage->SaveToFile()` để lưu ngay số dư mới xuống đĩa.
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
- **Mục đích:** Lọc danh sách lịch sử đơn hàng theo khoảng ngày giao dịch hoặc theo mã định danh của khách hàng để phục vụ tra cứu trên giao diện quản trị.

---

## 🖥️ V. TẦNG 4: ĐIỂM KHỞI CHẠY & KIỂM THỬ (`src/Main.cpp`)

Tập tin `src/Main.cpp` đóng vai trò là kịch bản kiểm thử tích hợp tự động toàn diện (Integration Test Suite) để chứng minh tính đúng đắn của toàn bộ 4 tầng kiến trúc trước hội đồng chấm thi:

1. **`TestAccounts()`:** Kiểm tra khởi tạo kho tài khoản, đăng ký người dùng mới, đăng nhập, nạp tiền vào ví và kiểm tra lưu trữ xuống `Accounts.csv`.
2. **`TestProducts()`:** Kiểm tra nạp danh mục sản phẩm đa hình từ `Products.csv`, tra cứu Bảng băm $O(1)$, kiểm tra thuật toán tìm kiếm theo tên và thuật toán cảnh báo tồn kho thấp.
3. **`TestCartAndOrder()`:** Kiểm tra quy trình bán hàng hoàn chỉnh: Thêm hàng vào giỏ, trừ tạm tồn kho, thực hiện lệnh Hoàn tác (Undo) LIFO hoàn lại kho, thanh toán `Checkout`, trừ tiền ví, xuất hóa đơn `.txt` và lưu vào `Orders.csv`.
4. **`TestPolymorphism()`:** Tạo một mảng `vector<Entity*>` chứa hỗn hợp con trỏ của `Account`, `FoodItem`, `ElectronicItem` và `Cart`, sau đó dùng một vòng lặp duy nhất gọi `pEntity->GetInfo()`. Minh chứng trực quan cho **Tính Đa Hình (Polymorphism)** và **Lớp Cơ Sở Trừu Tượng (Abstract Class)**.

---

## 🎯 VI. BẢNG TỔNG KẾT BÍ KÍP VẤN ĐÁP THEO CHỦ ĐỀ

| Chủ Đề Thầy Cô Hay Hỏi | Vị Trí Code Minh Chứng | Câu Trả Lời Ngắn Gọn Ăn Điểm Tuyệt Đối |
| :--- | :--- | :--- |
| **Tính Đa Hình (Polymorphism)** | `Libraries/Base.h` & `Libraries/Item.h` | Lớp `Entity` có hàm thuần ảo `virtual string GetInfo() const = 0;`. Các lớp con `Account`, `ShopItem`, `FoodItem`, `ElectronicItem` ghi đè hàm này để tự xuất thông tin đặc thù. Khi duyệt mảng con trỏ cha `Entity*`, chương trình tự động gọi đúng hàm của lớp con lúc chạy. |
| **Cơ Chế Bóc Tách CSV** | `Libraries/DataManager.cpp` (`ParseCSVLine`) | Tách cột thủ công bằng vòng lặp ký tự kết hợp cờ `inQuotes` theo chuẩn RFC 4180, xử lý an toàn dữ liệu có chứa dấu phẩy lồng trong dấu ngoặc kép. |
| **Cơ Chế dynamic_cast** | `Libraries/DataManager.cpp` (`SaveProducts`) | Sử dụng `dynamic_cast` để kiểm tra kiểu thực tế của đối tượng con trỏ cha `ShopItem*` lúc chạy, từ đó xuất đúng Hạn sử dụng (Food) hoặc Thời hạn bảo hành (Electronics). |
| **Cơ Chế Hoàn Tác (Undo)** | `Libraries/Cart.cpp` (`Undo`) | Áp dụng nguyên lý LIFO (vào sau ra trước) trên Danh sách liên kết đôi. Khi Undo, lấy node ở `tail`, hoàn trả lại số lượng tồn kho vào Bảng băm, rồi ngắt kết nối và giải phóng bộ nhớ của node đó với chi phí $O(1)$. |
| **Kiến Trúc 4 Tầng** | Cấu trúc thư mục dự án | Hệ thống phân tách độc lập: Tầng 1 (Tệp tin CSV) $\rightarrow$ Tầng 2 (RAM Storage & HashTable) $\rightarrow$ Tầng 3 (Dịch vụ nghiệp vụ & thuật toán) $\rightarrow$ Tầng 4 (Giao diện hiển thị), giúp mã nguồn dễ bảo trì, cô lập lỗi và không bị phụ thuộc vòng. |

