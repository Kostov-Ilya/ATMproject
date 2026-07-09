#pragma once
#include "includes.h"

template <typename T>
class Array {
private:
    T* data;
    int size;
    int count;
    int grow;
public:
    Array() {
        this->data = nullptr;
        this->size = 0;
        this->count = 0;
        this->grow = 1;
        cout << "array created" << "\n";
    }

    ~Array() {
        if (this->data != nullptr) {
            delete[] this->data;
            cout << "array memory freed" << "\n";
        }
    }

    Array(const Array& obj) {
        this->size = obj.size;
        this->count = obj.count;
        this->grow = obj.grow;

        if (obj.data != nullptr) {
            this->data = new T[this->size];
            for (int i = 0; i < this->count; i++) {
                this->data[i] = obj.data[i];
            }
            cout << "array copy constructor" << "\n";
        }
        else {
            this->data = nullptr;
        }
    }

    Array& operator=(const Array& obj) {
        if (this != &obj) {
            if (this->data != nullptr) {
                delete[] this->data;
            }

            this->size = obj.size;
            this->count = obj.count;
            this->grow = obj.grow;

            if (obj.data != nullptr) {
                this->data = new T[this->size];
                for (int i = 0; i < this->count; i++) {
                    this->data[i] = obj.data[i];
                }
                cout << "array operator=" << "\n";
            }
            else {
                this->data = nullptr;
            }
        }
        return *this;
    }

    int GetSize() const {
        return this->size;
    }

    void SetSize(int size, int grow = 1) {
        this->grow = grow;
        if (size == this->size) {
            return;
        }

        if (size == 0) {
            RemoveAll();
            return;
        }

        T* newData = new T[size];
        int elementsToCopy = (size < this->count) ? size : this->count;

        for (int i = 0; i < elementsToCopy; i++) {
            newData[i] = this->data[i];
        }

        if (this->data != nullptr) {
            delete[] this->data;
        }

        this->data = newData;
        this->size = size;

        if (this->count > size) {
            this->count = size;
        }

        cout << "array size set to " << size << " memory changed" << "\n";
    }

    int GetUpperBound() const {
        return this->count - 1;
    }

    bool IsEmpty() const {
        return this->count == 0;
    }

    void FreeExtra() {
        if (this->count == this->size) {
            return;
        }

        if (this->count == 0) {
            RemoveAll();
            return;
        }

        T* newData = new T[this->count];
        for (int i = 0; i < this->count; i++) {
            newData[i] = this->data[i];
        }

        delete[] this->data;
        this->data = newData;
        this->size = this->count;
        cout << "New size: " << this->size << "\n";
    }

    void RemoveAll() {
        if (this->data != nullptr) {
            delete[] this->data;
            this->data = nullptr;
            cout << "memory cleared" << "\n";
        }

        this->size = 0;
        this->count = 0;
    }

    T GetAt(int index) const {
        if (index < 0 || index >= this->count) {
            return T();
        }

        return this->data[index];
    }

    void SetAt(int index, const T& value) {
        if (index < 0 || index >= this->size) {
            return;
        }

        this->data[index] = value;

        if (index >= this->count) {
            this->count = index + 1;
        }
    }
    T& operator[](int index) {
        static T dummy;
        if (index < 0 || index >= this->size) {
            return dummy;
        }

        if (index >= this->count) {
            this->count = index + 1;
        }

        return this->data[index];
    }

    const T& operator[](int index) const {
        static T dummy;
        if (index < 0 || index >= this->count) {
            return dummy;
        }

        return this->data[index];
    }
    void Add(const T& value) {
        if (this->count >= this->size) {
            SetSize(this->size + this->grow, this->grow);
        }

        this->data[this->count] = value;
        this->count++;
    }

    void Append(const Array& obj) {
        int newCount = this->count + obj.count;
        if (newCount > this->size) {
            SetSize(newCount, this->grow);
        }

        for (int i = 0; i < obj.count; i++) {
            this->data[this->count] = obj.data[i];
            this->count++;
        }
        cout << "append completed" << "\n";
    }

    T* GetData() {
        return this->data;
    }

    const T* GetData() const {
        return this->data;
    }

    void InsertAt(int index, const T& value) {
        if (index < 0 || index > this->count) {
            return;
        }

        if (this->count >= this->size) {
            SetSize(this->size + this->grow, this->grow);
        }

        for (int i = this->count; i > index; i--) {
            this->data[i] = this->data[i - 1];
        }

        this->data[index] = value;
        this->count++;
    }

    void RemoveAt(int index) {
        if (index < 0 || index >= this->count) {
            return;
        }
        for (int i = index; i < this->count - 1; i++) {
            this->data[i] = this->data[i + 1];
        }
        this->count--;
    }
};