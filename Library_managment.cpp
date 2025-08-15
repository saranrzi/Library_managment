#include <iostream>
#include <unordered_map>
#include <vector>
#include <string>
#include <memory>

using namespace std;

// 1. تعریف کلاس DataType (برای انواع داده‌ها)
class DataType {
public:
    virtual string toString() const = 0;
    virtual bool validate(const string& value) const = 0;
    virtual bool compair(const DataType& other) const = 0;
    virtual ~DataType() {}
};

// کلاس IntegerType برای نوع داده عددی
class IntegerType : public DataType {
public:
    int value;
    IntegerType(int v) : value(v) {}

    bool validate(const string& value) const override {
        for (const char &c : value) {
            if (!isdigit(c)) {
                return false;
            }
        }
        return true;
    }

    string toString() const override {
        return "Integer: " + to_string(value);
    }

    bool compair(const DataType& other) const override{
        const IntegerType& otherInteger = dynamic_cast<const IntegerType&>(other);
        return value == otherInteger.value;
    }
};

// کلاس StringType برای نوع داده رشته‌ای
class StringType : public DataType {
public:
    string value;
    StringType(string v) : value(v) {}

    bool validate(const string& value) const override {
        return !value.empty();
    }

    string toString() const override {
        return "String: " + value;
    }

    bool compair(const DataType& other) const override {
        const StringType& otherString = dynamic_cast<const StringType&>(other);
        return value == otherString.value;
    }
};

// کلاس FloatType برای نوع داده اعشاری
class FloatType : public DataType {
public:
    float value;
    FloatType(float v) : value(v) {}

    bool validate(const string& value) const override {
        bool dotFound = false;
        for (char c : value) {
            if (c == '.') {
                if (dotFound) {
                    return false;
                }
                dotFound = true;
            } else if (!isdigit(c)) {
                return false;
            }
        }
        return true;
    }

    string toString() const override {
        return "Float: " + to_string(value);
    }

    bool compair(const DataType& other) const override {
        const FloatType& otherFloat = dynamic_cast<const FloatType&>(other);
        return value == otherFloat.value;
    }
};

// کلاس DateType برای نوع داده تاریخ
class DateType : public DataType {
public:
    int value;
    DateType() : value(0) {}

    bool validate(const string& value) const override {
        if (value.size() != 10) return false;
        if (value[4] != '-' || value[7] != '-') return false;
        for (int i = 0; i < value.size(); ++i) {
            if (i != 4 && i != 7 && !isdigit(value[i])) {
                return false;
            }
        }
        return true;
    }

    string toString() const override {
        return "Date: " + to_string(value);
    }

    bool compair(const DataType& other) const override {
        const DateType& otherDate = dynamic_cast<const DateType&>(other);
        return value == otherDate.value;
    }
};

// 2. تعریف کلاس Column (برای نگهداری اطلاعات ستون)
class Column {
private:
    string name;
    shared_ptr<DataType> dataType;
    bool isPrimaryKey;  // آیا این ستون کلید اصلی است؟

public:
    Column(const string& n, shared_ptr<DataType> type, bool pk = false)
        : name(n), dataType(type), isPrimaryKey(pk) {}

    void display() const {
        cout << "Column: " << name << ", Type: " << dataType->toString();
        if (isPrimaryKey) {
            cout << " (Primary Key)";
        }
        cout << endl;
    }

    string getColumnName() const { return name; }
    shared_ptr<DataType> getColumnType() const { return dataType; }
    bool isPrimary() const { return isPrimaryKey; }
};

// 3. تعریف کلاس Record (برای نگهداری مقادیر یک رکورد در جدول)
class Record {
private:
    vector<string> recordData;

public:
    Record(const vector<string>& data) : recordData(data) {}

    string getRecordInfo(int index) const {
        if (index >= 0 && index < recordData.size()) {
            return recordData[index];
        }
        return "";
    }

    void setRecordInfo(int index, const string& value) {
        if (index >= 0 && index < recordData.size()) {
            recordData[index] = value;
        }
    }

    void display() const {
        for (const auto& field : recordData) {
            cout << field << " ";
        }
        cout << endl;
    }
};

// 4. تعریف کلاس ForeignKey (برای مدیریت روابط کلید خارجی)
class ForeignKey {
private:
    string referencedTable;  // نام جدول مرجع
    string referencingColumn;  // ستون ارجاعی

public:
    ForeignKey(const string& refTable, const string& refColumn)
        : referencedTable(refTable), referencingColumn(refColumn) {}

    string getReferencedTable() const { return referencedTable; }
    string getReferencingColumn() const { return referencingColumn; }

    void display() const {
        cout << "Foreign Key: " << referencingColumn << " references " << referencedTable << endl;
    }

    // بررسی اعتبار کلید خارجی
    bool validateForeignKey(const string& value, vector<class Schema>& schemas) const;
};

// 5. تعریف کلاس Schema (برای نگهداری اطلاعات جدول)
class Schema {
private:
    string tableName;
    vector<Column> columns;
    vector<ForeignKey> foreignKeys;  // لیست روابط کلید خارجی
    vector<Record> records;  // رکوردهای جدول

public:
    Schema(const string& name) : tableName(name) {}

    void addColumn(const Column& column) {
        columns.push_back(column);
    }

    void addForeignKey(const ForeignKey& fk) {
        foreignKeys.push_back(fk);
    }

    void addRecord(const Record& record) {
        records.push_back(record);
    }

    vector<Record> getRecords() const {
        return records;
    }

    void display() const {
        cout << "Table: " << tableName << endl;
        for (const auto& col : columns) {
            col.display();
        }

        cout << "Foreign Keys: " << endl;
        for (const auto& fk : foreignKeys) {
            fk.display();
        }

        cout << "Records: " << endl;
        for (const auto& rec : records) {
            rec.display();
        }
    }

    string getTableName() const { return tableName; }
    vector<Column> getColumns() const { return columns; }
    vector<ForeignKey> getForeignKeys() const { return foreignKeys; }
};

// 6. تعریف کلاس Index (برای ایندکس گذاری)
class Index {
private:
    unordered_map<int, vector<int>> indexData;
    string columnName;

public:
    Index(const string& colName) : columnName(colName) {}

    void createIndex(const vector<Column>& columns, const vector<Record>& records) {
        indexData.clear();
        for (size_t i = 0; i < records.size(); ++i) {
            string key = records[i].getRecordInfo(0);  // Assuming the index is created on the first column
            try {
                int keyAsInt = std::stoi(key);  // Assuming we are indexing an integer column
                indexData[keyAsInt].push_back(i);
            } catch (const std::invalid_argument&) {
                cout << "Invalid key for indexing: " << key << endl;
            }
        }
    }

    vector<int> searchIndex(int value) const {
        if (indexData.find(value) != indexData.end()) {
            return indexData.at(value);
        }
        return {};
    }

    void display() const {
        cout << "Index for column: " << columnName << endl;
        for (const auto& pair : indexData) {
            cout << "Key: " << pair.first << ", Records: ";
            for (const auto& record : pair.second) {
                cout << record << " ";
            }
            cout << endl;
        }
    }
};

// 7. تعریف کلاس Transaction (برای مدیریت تراکنش‌ها)
class Transaction {
private:
    vector<pair<string, Record>> changes;  // تغییرات در جدول

public:
    void addChange(const string& tableName, const Record& record) {
        changes.push_back(make_pair(tableName, record));  // افزودن تغییرات به لیست
    }

    void commit(vector<Schema>& schemas) {
        cout << "Committing transaction..." << endl;
        for (const auto& change : changes) {
            Schema* schema = getSchema(change.first, schemas);  // پیدا کردن جدول بر اساس نام
            if (schema) {
                schema->addRecord(change.second);  // اضافه کردن رکورد به جدول
                cout << "Record added to table: " << change.first << endl;
            }
        }
        changes.clear();  // پاک کردن تغییرات پس از commit
    }

    void rollback() {
        cout << "Rolling back transaction..." << endl;
        changes.clear();  // پاک کردن تغییرات در صورت rollback
    }

private:
    Schema* getSchema(const string& tableName, vector<Schema>& schemas) {
        for (auto& schema : schemas) {
            if (schema.getTableName() == tableName) {
                return &schema;  // بازگشت جدول پیدا شده
            }
        }
        return nullptr;  // اگر جدول پیدا نشد
    }
};

// 8. تعریف کلاس Database (برای مدیریت جداول و روابط)
class Database {
private:
    vector<Schema> schemas;

public:
    void addSchema(const Schema& schema) {
        schemas.push_back(schema);
    }

    Schema* getSchema(const string& tableName) {
        for (auto& schema : schemas) {
            if (schema.getTableName() == tableName) {
                return &schema;
            }
        }
        return nullptr;
    }

    void display() const {
        for (const auto& schema : schemas) {
            schema.display();
        }s
    }
};

// استفاده از کلاس‌ها برای ایجاد یک جدول و روابط
int main() {
    // ایجاد جدول Books
    Schema booksSchema("Books");
    booksSchema.addColumn(Column("Book_ID", make_shared<IntegerType>(0), true));  // کلید اصلی
    booksSchema.addColumn(Column("Title", make_shared<StringType>("")));
    booksSchema.addColumn(Column("Author", make_shared<StringType>("")));
    booksSchema.addColumn(Column("Year_of_Publication", make_shared<IntegerType>(0)));
    booksSchema.addColumn(Column("Author_ID", make_shared<IntegerType>(0)));  // اضافه کردن Author_ID به Books

    // ایجاد جدول Authors
    Schema authorsSchema("Authors");
    authorsSchema.addColumn(Column("Author_ID", make_shared<IntegerType>(0), true));  // کلید اصلی
    authorsSchema.addColumn(Column("Author_Name", make_shared<StringType>("")));

    // ایجاد رابطه کلید خارجی بین Authors و Books
    ForeignKey fk("Authors", "Author_ID");
    booksSchema.addForeignKey(fk);

    // ایجاد دیتابیس و اضافه کردن جداول به آن
    Database db;
    db.addSchema(booksSchema);
    db.addSchema(authorsSchema);

    // نمایش ساختار جداول و روابط
    cout << "Displaying Tables and Relationships:" << endl;
    db.display();
    cout << endl;

    // اضافه کردن رکورد به جدول Authors
    Record newAuthor({"1", "Bjarne Stroustrup"});
    authorsSchema.addRecord(newAuthor);

    // اضافه کردن رکورد به جدول Books و لینک به Author_ID
    Record newBook({"1", "The C++ Programming Language", "Bjarne Stroustrup", "1985", "1"});
    booksSchema.addRecord(newBook);

    // نمایش رکوردهای جدید جدول Books و Authors
    cout << "New Book Added:" << endl;
    booksSchema.display();
    cout << endl;

    cout << "New Author Added:" << endl;
    authorsSchema.display();
    cout << endl;

    // مدیریت تراکنش‌ها
    Transaction transaction;
    transaction.addChange("Books", Record({"2", "Effective C++", "Scott Meyers", "1995", "2"}));
    transaction.addChange("Authors", Record({"2", "Scott Meyers"}));
    transaction.commit(db.getSchemas());

    cout << "After Transaction Commit:" << endl;
    db.display();

    return 0;
}
