# 📖 CẨM NANG GIẢI PHẪU TỪNG DÒNG CODE CHI TIẾT (PBL2 BACKEND)
### DÀNH CHO BẢO VỆ VẤN ĐÁP ĐIỂM TỐI ĐA TRƯỚC HỘI ĐỒNG THI

> **Mục tiêu tài liệu:** Đi qua **từng dòng lệnh, từng phương thức** trong toàn bộ các file `.h` và `.cpp` của hệ thống Backend, chỉ rõ: Cú pháp này là gì? Tại sao phải viết như thế này? Nếu không có dòng này thì hệ thống sẽ bị lỗi gì?

---

# 1. `Libraries/Base.h` (Lớp Cơ sở Trừu tượng)
*File này chỉ có 20 dòng nhưng là gốc rễ của tính Đóng gói và Đa hình toàn hệ thống.*

* **Dòng 1:** `#pragma once`  
  * *Tác dụng:* Chỉ thị tiền xử lý (Preprocessor Directive). Đảm bảo file header này chỉ được include một lần duy nhất trong một đơn vị biên dịch, tránh lỗi biên dịch "redefinition of class Entity".
* **Dòng 2:** `#include <string>`  
  * *Tác dụng:* Nạp thư viện chuỗi chuẩn của C++ để sử dụng kiểu `std::string`.
* **Dòng 7:** `class Entity {`  
  * *Tác dụng:* Khai báo lớp cơ sở `Entity`. Mọi đối tượng nghiệp vụ (`Account`, `ShopItem`, `Cart`, `Wallet`) đều kế thừa từ đây.
* **Dòng 8:** `protected:`  
  * *Tác dụng:* Khai báo phạm vi truy cập được bảo vệ. Chỉ chính lớp `Entity` và các lớp con kế thừa (`Account`, `ShopItem`, `Cart`, `Wallet`) mới được truy cập trực tiếp thành viên bên dưới; toàn bộ mã nguồn bên ngoài (`UI.cpp`, `Cart.cpp`, `ProductStorage.cpp`, `ProductService.cpp`) bắt buộc phải thông qua cặp hàm `getName()` / `setName()` để đảm bảo tính Đóng gói (Encapsulation).
* **Dòng 9:** `std::string Name;`  
  * *Tác dụng:* Thuộc tính lưu tên định danh của thực thể (ví dụ: tên tài khoản, tên sản phẩm, "Giỏ hàng của Khách A").
* **Dòng 11:** `public:`  
  * *Tác dụng:* Khai báo phạm vi truy cập công khai cho các hàm khởi tạo, hàm hủy và giao diện phương thức bên dưới.
* **Dòng 12:**  
  ```cpp
  Entity(const std::string& name = "") : Name(name) {}
  ```
  * *Tác dụng:* Hàm khởi tạo (Constructor). Tham số mặc định `name = ""` giúp có thể tạo `Entity()` rỗng hoặc truyền tên vào qua tham chiếu hằng (`const std::string&`) để tránh copy chuỗi không cần thiết. Đoạn `: Name(name)` là **Member Initializer List**, gán giá trị trực tiếp ngay khi ô nhớ được cấp phát, nhanh hơn phép gán trong thân `{ Name = name; }`.
* **Dòng 13:** `virtual ~Entity() {}`  
  * *Tác dụng:* **Destructor ảo (Virtual Destructor)**. CỰC KỲ QUAN TRỌNG! Nếu xóa đối tượng con thông qua con trỏ lớp cha (ví dụ `Entity* ptr = new Account(); delete ptr;`), nếu không có chữ `virtual`, C++ chỉ gọi destructor của `Entity` mà bỏ qua destructor của `Account` $\rightarrow$ gây rò rỉ bộ nhớ (Memory Leak). Có chữ `virtual` giúp C++ kích hoạt đúng destructor của lớp con.
* **Dòng 15–16:** `std::string getName() const { return Name; }` và `void setName(const std::string& name) { Name = name; }`  
  * *Tác dụng:* Cặp hàm Getter/Setter chuẩn của OOP dùng để đọc và cập nhật thuộc tính `protected: Name` từ bên ngoài lớp.
* **Dòng 19:** `virtual std::string GetInfo() const = 0;`  
  * *Tác dụng:* **Phương thức thuần ảo (Pure Virtual Function)**.  
    - `virtual`: Kích hoạt cơ chế liên kết động (Dynamic Binding).  
    - `const`: Cam kết hàm này chỉ đọc dữ liệu, không làm thay đổi bất kỳ thuộc tính nào của đối tượng.  
    - `= 0`: Biến `Entity` thành **Lớp trừu tượng (Abstract Class)**, ngăn cản việc khởi tạo đối tượng `Entity` chung chung và ép buộc 100% lớp con kế thừa phải tự viết hàm `GetInfo()` này.

---

# 2. `Libraries/DLinkedList.h` (Danh sách Liên kết Đôi)
*File này tự xây dựng mắt xích liên kết 2 chiều bằng con trỏ thuần.*

* **Dòng 6:** `template <typename T>`  
  * *Tác dụng:* Khuôn mẫu lớp (Template). Giúp nút `Node` có thể chứa bất kỳ kiểu dữ liệu nào: số nguyên, chuỗi, hoặc struct `CartItem`.
* **Dòng 7:** `struct Node {`  
  * *Tác dụng:* Dùng `struct` vì đây là cấu trúc dữ liệu thuần, các con trỏ `prev`, `next` cần để `public` để các thuật toán bên ngoài dễ dàng truy cập nối dây trong thời gian $O(1)$.
* **Dòng 8–10:**  
  ```cpp
  T value;
  Node<T>* prev;
  Node<T>* next;
  ```
  * *Tác dụng:* `value` lưu dữ liệu; `prev` là con trỏ trỏ về nút liền trước; `next` là con trỏ trỏ tới nút liền sau.
* **Dòng 12–13:**  
  ```cpp
  Node(const T& val = T(), Node<T>* prevNode = nullptr, Node<T>* nextNode = nullptr)
      : value(val), prev(prevNode), next(nextNode) {}
  ```
  * *Tác dụng:* Constructor khởi tạo nút. Mặc định `prev` và `next` đều bằng `nullptr` (chưa nối vào đâu).
* **Dòng 18–32:** `void Insert(Node<T>* target)`  
  * *Tác dụng:* Chèn nút `target` vào ngay sau nút hiện tại (`this`).  
  * *Giải thích từng dòng:*  
    - `if (target == nullptr || target == this) return;`: Kiểm tra phòng vệ, không chèn nút rỗng hoặc tự chèn chính nó.  
    - `Node<T>* oldNext = this->next;`: Lưu lại địa chỉ của nút đang đứng sau `this` để không bị mất dấu.  
    - `this->next = target; target->prev = this;`: Nối nút hiện tại với `target`.  
    - `target->next = oldNext;`: Nối đuôi của `target` với nút đứng sau cũ.  
    - `if (oldNext != nullptr) oldNext->prev = target;`: Nếu nút đứng sau cũ tồn tại, cập nhật con trỏ lùi của nó trỏ về `target`.
* **Dòng 35–46:** `void Remove()`  
  * *Tác dụng:* Nút tự ngắt kết nối khỏi chuỗi mà không làm đứt đoạn đoàn tàu.  
  * *Giải thích từng dòng:*  
    - `if (this->prev != nullptr) this->prev->next = this->next;`: Nút đằng trước bỏ qua `this`, trỏ thẳng tới nút đằng sau.  
    - `if (this->next != nullptr) this->next->prev = this->prev;`: Nút đằng sau bỏ qua `this`, trỏ ngược lại nút đằng trước.  
    - `this->prev = nullptr; this->next = nullptr;`: Cô lập hoàn toàn hai con trỏ của nút này để chuẩn bị giải phóng bộ nhớ an toàn.

---

# 3. `Libraries/HashTable.h` (Bảng Băm Tự Cài Đặt)
*File chứa toàn bộ thuật toán băm DJB2, Separate Chaining và Rehash.*

* **Dòng 8–17:** `struct HashNode<T>`  
  * *Tác dụng:* Mắt xích trong mỗi bucket. Chứa `std::string key` (khóa tra cứu, ví dụ mã SP hoặc Username), `T value` (giá trị lưu trữ), và 2 con trỏ `prev`, `next` của liên kết đôi.
* **Dòng 23:** `template <typename T> class HashTable {`  
  * *Tác dụng:* Lớp bảng băm tổng quát. Dùng `class` để đóng gói dữ liệu mảng bucket vào `private`.
* **Dòng 25–28:**  
  ```cpp
  HashNode<T>** buckets;         // Mảng con trỏ động chứa các danh sách liên kết
  int capacity;                  // Sức chứa của mảng bucket (mặc định ban đầu 101)
  int sizeCount;                 // Số lượng phần tử thực tế đang lưu trong bảng
  float loadFactorThreshold;     // Ngưỡng quá tải để kích hoạt Rehash (0.75f)
  ```
  * *Tác dụng:* `HashNode<T>**` là con trỏ cấp 2, quản lý một mảng động các con trỏ `HashNode<T>*`.
* **Dòng 31–40:** `int HashFunction(const std::string& key) const`  
  * *Tác dụng:* **Thuật toán băm chuỗi DJB2**.  
  * *Giải thích từng dòng:*  
    - `unsigned long hash = 5381;`: Khởi tạo bằng số nguyên tố kỳ diệu 5381 do GS. Dan Bernstein chứng minh giúp giảm va chạm băm tốt nhất.  
    - `hash = hash * 33 + c;`: Mỗi ký tự được nhân dồn với 33. Phép nhân 33 phân tán các bit nhị phân rất đều trên toàn bộ không gian số nguyên.  
    - `return (int)(hash % capacity);`: Lấy số dư chia cho kích thước bảng để ép giá trị băm về chỉ số hợp lệ trong khoảng `[0, capacity - 1]`.
* **Dòng 43–75:** `void Rehash()`  
  * *Tác dụng:* Nở rộng bảng khi bị đầy để giữ tốc độ tra cứu luôn là $O(1)$.  
  * *Giải thích từng dòng:*  
    - `int newCapacity = capacity * 2 + 1;`: Tăng kích thước lên hơn gấp đôi (chọn số lẻ để hàm băm phân bố đều hơn).  
    - Cấp phát mảng mới: `HashNode<T>** newBuckets = new HashNode<T>*[newCapacity];` và khởi tạo tất cả bằng `nullptr`.  
    - Hai vòng lặp lồng nhau duyệt qua từng bucket cũ và từng node trong bucket đó:  
      * Tính chỉ số mới: `int newIndex = HashFunction(current->key);` (với capacity mới).  
      * Nối node cũ vào đầu bucket mới `newBuckets[newIndex]`.  
    - `delete[] buckets;`: Thu hồi mảng con trỏ cũ.  
    - `buckets = newBuckets; capacity = newCapacity;`: Trỏ sang mảng mới.
* **Dòng 78–79:**  
  ```cpp
  HashTable(const HashTable&);
  HashTable& operator=(const HashTable&);
  ```
  * *Tác dụng:* Khai báo Copy Constructor và toán tử gán trong `private` nhưng không viết thân hàm. **Mục đích:** Ngăn chặn việc copy ngầm đối tượng `HashTable`, tránh lỗi **double-free** (2 bảng băm cùng trỏ vào 1 vùng nhớ, khi 1 bảng hủy sẽ làm bảng kia crash).
* **Dòng 83–96:** `HashTable(int initCapacity = 101, float threshold = 0.75f)`  
  * *Tác dụng:* Constructor khởi tạo bảng băm, cấp phát mảng `buckets = new HashNode<T>*[capacity]` và gán toàn bộ bằng `nullptr`.
* **Dòng 99–102:** `~HashTable()`  
  * *Tác dụng:* Destructor tự động dọn dẹp bộ nhớ: gọi `Clear()` xóa hết các node trong từng bucket, sau đó `delete[] buckets` xóa mảng con trỏ.
* **Dòng 105–133:** `void Insert(const std::string& key, const T& value)`  
  * *Tác dụng:* Thêm mới hoặc cập nhật.  
  * *Giải thích:* Tính `index = HashFunction(key)`. Duyệt bucket xem key đã có chưa; nếu có thì ghi đè `current->value = value`. Nếu chưa có, kiểm tra nếu `(sizeCount + 1) * 1.0f / capacity > threshold` thì gọi `Rehash()`. Tạo node mới `new HashNode` và móc vào đầu bucket `buckets[index]`. Tăng `sizeCount++`.
* **Dòng 136–148:** `T* Search(const std::string& key) const`  
  * *Tác dụng:* Tìm kiếm theo khóa. Duyệt bucket tại `HashFunction(key)`. Nếu thấy `current->key == key`, trả về **địa chỉ của giá trị** `&(current->value)`. Nếu không thấy, trả về `nullptr`.  
  * *Tại sao trả về `T*`?* Để bên ngoài có thể vừa đọc dữ liệu, vừa sửa trực tiếp dữ liệu gốc trên RAM mà không cần copy.
* **Dòng 161–184:** `bool Remove(const std::string& key)`  
  * *Tác dụng:* Xóa phần tử theo key. Tìm thấy node thì ngắt liên kết `prev`/`next`, gọi `delete current`, giảm `sizeCount--` và trả về `true`.
* **Dòng 216–226:** `std::vector<T> GetAllValues() const`  
  * *Tác dụng:* Duyệt toàn bộ các bucket và gom tất cả giá trị `current->value` vào một `std::vector<T>` để đưa lên giao diện bảng ImGui.

---

# 4. `Libraries/Item.h` (Đa hình Hàng hóa)
*File thể hiện tính Kế thừa và Đa hình sâu sắc.*

* **Dòng 10–26:** `class ShopItem : public Entity`  
  * *Tác dụng:* Lớp cha đại diện hàng hóa chung kế thừa từ `Entity`.  
  * *Các thuộc tính:* `ProductID` (Mã SP), `Category` (Phân loại: Food/Electronics), `Price` (Giá bán), `QuantityRemaining` (Số lượng tồn kho), `Description` (Mô tả).  
  * *Hàm `GetInfo()` (dòng 23):* Ghi đè hàm thuần ảo của `Entity`, trả về chuỗi gồm Mã, Tên, Giá và Tồn kho.
* **Dòng 31–51:** `class FoodItem : public ShopItem`  
  * *Tác dụng:* Lớp con kế thừa `ShopItem`, đại diện cho Thực phẩm.  
  * *Thuộc tính bổ sung:* `ManufactureDate` (Ngày sản xuất), `ExpiryDate` (Hạn sử dụng) theo định dạng `YYYY-MM-DD`.  
  * *Constructor (dòng 37):* Gọi constructor của lớp cha `ShopItem(...)` và ép cứng `Category = "Food"`.  
  * *Hàm `GetInfo()` (dòng 48):* Ghi đè tiếp, bổ sung thêm thông tin Hạn sử dụng vào chuỗi kết quả.
* **Dòng 56–77:** `class ElectronicItem : public ShopItem`  
  * *Tác dụng:* Lớp con kế thừa `ShopItem`, đại diện cho Đồ điện tử.  
  * *Thuộc tính bổ sung:* `WarrantyMonths` (Số tháng bảo hành), `PowerWatts` (Công suất tiêu thụ điện).  
  * *Constructor (dòng 62):* Gọi constructor cha và ép cứng `Category = "Electronics"`.  
  * *Hàm `GetInfo()` (dòng 74):* Ghi đè, bổ sung thông tin số tháng bảo hành và công suất Watt.

---

# 5. `Libraries/Trade.h` & `Account.h` (Ví tiền & Tài khoản)

### `Trade.h`
* **Dòng 7–16:** `class Wallet : public Entity`  
  * *Tác dụng:* Ví tiền điện tử giao dịch. Thuộc tính `Balance` (số dư) kiểu `unsigned long long` để không bao giờ bị âm và lưu được số tiền lớn.
* **Dòng 20–22:** `bool addBalance(unsigned long long amount)`  
  * *Tác dụng:* Nạp thêm tiền vào ví: `Balance += amount;`.
* **Dòng 24–29:** `bool costBalance(unsigned long long amount)`  
  * *Tác dụng:* Trừ tiền mua hàng. Kiểm tra nếu `Balance < amount` thì từ chối (trả về `false`); nếu đủ tiền thì `Balance -= amount` và trả về `true`.
* **Dòng 35:** `string GetInfo() const override`  
  * *Tác dụng:* Ghi đè hàm thuần ảo của `Entity` để trả về thông tin số dư ví.

### `Account.h`
* **Dòng 13–16:** `enum Role { Admin = 0, User = 1 };`  
  * *Tác dụng:* Kiểu liệt kê phân quyền: `Admin` (toàn quyền quản trị kho), `User` (khách hàng mua sắm).
* **Dòng 18:** `class Account : public Entity`  
  * *Thuộc tính private:* `UID` (Mã định danh), `Username`, `Password`, `Permission` (Role), và đối tượng ví tiền `Wallet UserWallet`.
* **Dòng 38–41:** `bool VerifyPassword(const string& inputPassword) const`  
  * *Tác dụng:* So khớp chuỗi `Password == inputPassword`. Giấu biến `Password` trong private để đảm bảo tính đóng gói.
* **Dòng 55 & 59–61:** `Wallet& getWallet()` và `bool costBalance(unsigned long long amount)`  
  * *Tác dụng:* `costBalance` là hàm ủy quyền (Delegation), gọi trực tiếp `UserWallet.CostMoney(amount)` để khấu trừ tiền khi thanh toán. Khi cần nạp tiền vào ví của tài khoản, bên ngoài gọi qua `acc->getWallet().AddMoney(amount)` (lớp `Account` không khai báo riêng hàm `addBalance`).

---

# 6. `Libraries/Cart.h` & `Cart.cpp` (Giỏ hàng & Hoàn tác Undo)

### `Cart.h`
* **Dòng 14–26:** `struct CartItem`  
  * *Tác dụng:* Cấu trúc lưu 1 món trong giỏ: `ProductID`, `ProductName`, `Category`, `Quantity`, `UnitPrice` (đơn giá cố định lúc mua - snapshot), `SubTotal = Quantity * UnitPrice`.
* **Dòng 31–40:** `class Cart : public Entity`  
  * *Thuộc tính private:*  
    - `Node<CartItem>* head`: Quản lý nút đầu giỏ hàng.  
    - `Node<CartItem>* tail`: Quản lý nút cuối giỏ hàng, đồng thời làm **Đỉnh Ngăn xếp (Top of Stack)** cho thao tác Undo.  
    - `int totalItems`: Số lượng loại mặt hàng trong giỏ.  
    - Chặn copy constructor và `operator=` trong `private` để tránh lỗi double-free.

### `Cart.cpp`
* **Dòng 23–55:** `bool Cart::AddItem(ShopItem* product, int quantity)`  
  * *Tác dụng:* Thêm hàng vào giỏ và thực hiện **Soft Reservation** (giữ chỗ kho).  
  * *Giải thích từng dòng:*  
    - `if (product == nullptr || quantity <= 0) return false;`: Kiểm tra an toàn.  
    - `if (product->QuantityRemaining < quantity) return false;`: Kiểm tra tồn kho còn đủ bán không.  
    - `product->QuantityRemaining -= quantity;`: **Trừ tạm thời tồn kho trên RAM ngay lập tức!**  
    - `CartItem item(...); Node<CartItem>* newNode = new Node<CartItem>(item);`: Tạo node liên kết đôi mới.  
    - `if (head == nullptr) { head = tail = newNode; } else { tail->Insert(newNode); tail = newNode; }`: Chèn vào đuôi danh sách trong $O(1)$ và cập nhật `tail`.
* **Dòng 60–88:** `bool Cart::Undo(HashTable<ShopItem*> &productTable, CartItem &undoneItem)`  
  * *Tác dụng:* **Hoàn tác món vừa chọn theo cơ chế LIFO (Ngăn xếp)**.  
  * *Giải thích từng dòng:*  
    - `if (IsEmpty()) return false;`: Giỏ rỗng thì không thể hoàn tác.  
    - `undoneItem = tail->value;`: Đọc món hàng ở đỉnh ngăn xếp (`tail`).  
    - `ShopItem** pProduct = productTable.Search(undoneItem.ProductID);`: Tra cứu lại món hàng đó trong Bảng băm kho hàng.  
    - `(*pProduct)->QuantityRemaining += undoneItem.Quantity;`: **Cộng trả lại số lượng vào kho!**  
    - `Node<CartItem>* toDelete = tail; tail = tail->prev;`: Lùi con trỏ đuôi `tail` về nút trước trong $O(1)$.  
    - `toDelete->Remove(); delete toDelete;`: Ngắt liên kết và giải phóng bộ nhớ node bị hủy.  
    - `if (tail == nullptr) head = nullptr;`: Nếu giỏ hết sạch thì reset `head`.
* **Dòng 93–114:** `void Cart::Clear(HashTable<ShopItem*> *productTableToRestore)`  
  * *Tác dụng:* Xóa sạch giỏ hàng. Nếu truyền bảng băm vào (khách hủy giỏ), chạy vòng lặp cộng trả lại toàn bộ tồn kho. Nếu truyền `nullptr` (sau khi thanh toán thành công), chỉ giải phóng bộ nhớ các node mà không hoàn kho.
* **Dòng 244–297:** `bool Cart::ExportReceiptTXT(...)`  
  * *Tác dụng:* Dùng `ofstream outFile(filePath)` xuất hóa đơn bán lẻ dạng bảng ra tệp văn bản `Invoices/HD_ORDxxxx.txt`. Sử dụng `<iomanip>` (`setw`, `left`, `right`) để căn chỉnh lề thẳng hàng như phiếu in nhiệt siêu thị.

---

# 7. `Libraries/DataManager.h` & `DataManager.cpp` (Xử lý CSV)

* **`DataManager.cpp` Dòng 9–35:** `vector<string> DataManager::ParseCSVLine(const string &line)`  
  * *Tác dụng:* **Thuật toán bóc tách CSV chuẩn RFC 4180**.  
  * *Giải thích từng dòng:*  
    - Dùng cờ `bool insideQuotes = false;` để ghi nhận trạng thái con trỏ đang ở trong hay ngoài dấu ngoặc kép.  
    - Duyệt qua từng ký tự `c = line[i]`:  
      * Nếu gặp `"`: Nếu 2 dấu ngoặc kép đứng sát nhau `""` (dấu nháy kép escape theo chuẩn CSV) thì thêm 1 dấu `"` vào `token` và nhảy cóc `i++`; nếu là nháy đơn thì đảo cờ `insideQuotes = !insideQuotes;`.  
      * Nếu gặp `,` mà `!insideQuotes`: Đây là ranh giới cột! Đẩy `token` vào mảng `result` và reset `token = ""`.  
      * Các ký tự khác (kể cả dấu phẩy nhưng đang ở trong ngoặc kép `insideQuotes == true`) thì cộng dồn vào `token += c`.
* **Dòng 40–63:** `string DataManager::EscapeCSV(const string &text)`  
  * *Tác dụng:* Nếu chuỗi chứa dấu phẩy `,`, dấu nháy kép `"` hoặc dấu xuống dòng, tự động bọc chuỗi lại trong cặp `"` và nhân đôi các dấu nháy kép bên trong thành `""`.
* **Dòng 70–89:** `bool DataManager::ReadCSV(...)`  
  * *Tác dụng:* Mở file bằng `ifstream inFile(filePath)`. Nếu `skipHeader == true`, gọi `getline` 1 lần để bỏ qua dòng tiêu đề. Lặp `while (getline(inFile, line))` đưa từng dòng vào `ParseCSVLine` rồi lưu vào ma trận `vector<vector<string>> rows`.
* **Dòng 118–133:** `bool DataManager::AppendCSVRow(...)`  
  * *Tác dụng:* Mở file bằng `ofstream outFile(filePath, ios::app);`. Cờ `ios::app` giúp con trỏ nhảy ngay xuống cuối file để ghi thêm 1 dòng mới mà không cần đọc lại hay xóa file cũ, cực kỳ tối ưu cho việc ghi đơn hàng mới vào `Orders.csv`.  
  *(Lưu ý: `DataManager` là CSV Engine độc lập chỉ gồm 5 hàm xử lý CSV thuần túy; logic chuyển đổi dữ liệu sang `Account`, `ShopItem*`, `OrderRecord` nằm trong các lớp `*Storage`.)*

---

# 8. `Libraries/ProductStorage.cpp` & `ProductService.cpp`

### `ProductStorage.cpp` (Kho dữ liệu RAM)
* **Dòng 11–14:** Constructor tự động gọi `LoadFromFile()` để nạp toàn bộ hàng hóa từ `Products.csv` vào Bảng băm `productTable`.
* **Dòng 16–24:** Destructor gọi `productTable.GetAllValues()` duyệt qua từng con trỏ `ShopItem*` để gọi lệnh `delete` giải phóng vùng nhớ Heap sạch sẽ, tránh rò rỉ RAM.
* **Dòng 31–83:** `bool ProductStorage::LoadFromFile()`  
  * *Tác dụng:* Đọc `Products.csv` qua `DataManager::ReadCSV`. Tùy cột `Category` là `"Food"` hay `"Electronics"` mà cấp phát đa hình `new FoodItem(...)` hoặc `new ElectronicItem(...)`, rồi chèn vào Bảng băm `productTable`.
* **Dòng 86–126:** `bool ProductStorage::SaveToFile()`  
  * *Tác dụng:* Trích xuất toàn bộ con trỏ `ShopItem*` từ `productTable`, dùng `dynamic_cast<FoodItem*>(item)` và `dynamic_cast<ElectronicItem*>(item)` để lấy đúng thuộc tính chuyên biệt xuất thành từng cột rồi gọi `DataManager::WriteCSV`.
* **Dòng 133–139:** `ShopItem* ProductStorage::GetByID(const string& productID)`  
  * *Tác dụng:* Tra cứu sản phẩm trong Bảng băm với tốc độ $O(1)$.
* **Dòng 147–157:** `bool ProductStorage::AddProduct(ShopItem* newItem)`  
  * *Tác dụng:* Cơ chế Write-Through: Kiểm tra trùng mã $\rightarrow$ `productTable.Insert(...)` vào RAM $\rightarrow$ gọi ngay `SaveToFile()` ghi xuống CSV.
* **Dòng 160–193:** `bool ProductStorage::UpdateProduct(ShopItem* updatedItem)`  
  * *Tác dụng:* Cập nhật thuộc tính cơ bản và dùng `dynamic_cast` cập nhật thuộc tính riêng của `FoodItem`/`ElectronicItem`, sau đó gọi `SaveToFile()`.
* **Dòng 226–240:** `bool ProductStorage::RemoveProduct(const string& productID)`  
  * *Tác dụng:* Xóa sản phẩm: Xóa khỏi Bảng băm `productTable.Remove`, gọi `delete itemToDelete` thu hồi RAM, và gọi `SaveToFile()` đồng bộ lại CSV.

### `ProductService.cpp` (Nghiệp vụ thông minh)
* **Dòng 21–51:** `vector<ShopItem*> ProductService::SearchByName(const string& keyword)`  
  * *Tác dụng:* Tìm kiếm gần đúng. Lấy tên sản phẩm qua `item->getName()`, dùng vòng lặp chuyển `keyword` và `itemName` sang chữ thường bằng `tolower`, sau đó dùng `lowerName.find(lowerKey) != string::npos` để lọc các món khớp từ khóa.
* **Dòng 69–82:** `vector<ShopItem*> ProductService::GetLowStockProducts(int threshold = 5)`  
  * *Tác dụng:* Quét toàn bộ kho, lọc các món có `QuantityRemaining < threshold` để gửi cảnh báo đỏ cho Admin nhập hàng.
* **Dòng 106–122:** `vector<FoodItem*> ProductService::GetExpiringFoodProducts(const string& alertDate)`  
  * *Tác dụng:* Lọc thực phẩm cận date/hết hạn. Dùng `dynamic_cast<FoodItem*>` tách riêng các món đồ ăn, rồi so sánh chuỗi ngày theo chuẩn ISO 8601: `food->ExpiryDate <= alertDate`.

---

# 9. `Libraries/OrderStorage.cpp` & `OrderManager.cpp`

### `OrderStorage.cpp` (Lưu trữ đơn hàng)
* **Dòng 23–64:** `LoadFromFile()` và `SaveToFile()` đọc/ghi toàn bộ danh sách đơn hàng giữa `orderList` (`vector<OrderRecord>`) và `Orders.csv`.
* **Dòng 67–77:** `bool OrderStorage::AddOrder(const OrderRecord& order)`  
  * *Tác dụng:* Lưu đơn hàng mới vào `orderList` trên RAM và gọi `DataManager::AppendCSVRow` ghi nối tiếp vào đuôi file `Orders.csv`.

### `OrderManager.cpp` (Điều phối thanh toán)
* **Dòng 30–36:** `string OrderManager::GetCurrentDateTime()`  
  * *Tác dụng:* Dùng thư viện `<ctime>` (`time(nullptr)`, `localtime`, `strftime`) tự động lấy ngày giờ thực tế từ đồng hồ Windows theo định dạng `YYYY-MM-DD HH:MM`.
* **Dòng 79–95:** `string OrderManager::GenerateOrderID()`  
  * *Tác dụng:* Tự động sinh mã đơn hàng tuần tự. Quét toàn bộ danh sách đơn cũ, tìm mã số lớn nhất (ví dụ `1005`) rồi cộng thêm 1 thành `ORD1006`.
* **Dòng 101–158:** `bool OrderManager::Checkout(Cart& cart, Account& customer, ...)`  
  * *Tác dụng:* **Quy trình thanh toán toàn diện:**  
    1. Kiểm tra giỏ rỗng (`cart.IsEmpty()`) và tổng tiền hợp lệ (`totalAmount > 0`).  
    2. Kiểm tra và khấu trừ số dư ví: `customer.costBalance(totalAmount)`.  
    3. Cập nhật số dư mới của khách vào `Accounts.csv` qua `accountStorage->UpdateAccount(customer)`.  
    4. Lấy ngày giờ thực tế `GetCurrentDateTime()`.  
    5. Sinh mã đơn hàng mới `GenerateOrderID()`.  
    6. Tạo `OrderRecord` và lưu vào `Orders.csv` qua `orderStorage->AddOrder`.  
    7. Xuất hóa đơn ra file text qua `cart.ExportReceiptTXT`.  
    8. Dọn sạch giỏ hàng bằng `cart.Clear(nullptr)` (không hoàn kho).
* **Dòng 165–173:** `unsigned long long OrderManager::GetTotalRevenue() const`  
  * *Tác dụng:* Chạy vòng lặp cộng dồn `TotalAmount` của tất cả đơn hàng để tính tổng doanh thu toàn cửa hàng.
* **Dòng 182–209:** `FilterByDate(fromDate, toDate)` và `FilterByCustomer(uid)`  
  * *Tác dụng:* Lọc báo cáo tài chính theo khoảng thời gian và lọc lịch sử mua sắm riêng của từng khách hàng.
