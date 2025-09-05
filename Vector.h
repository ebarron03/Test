#ifndef VECTOR_H
#define VECTOR_H

#include <algorithm> // std::random_access_iterator_tag
#include <cstddef> // size_t
#include <stdexcept> // std::out_of_range
#include <type_traits> // std::is_same

template <class T>
class Vector {
public:
    class iterator;
private:
    T* array;
    size_t _capacity, _size;

    // You may want to write a function that grows the vector
    void grow() {
        T* newArray = new T[_capacity*2];
        for (size_t i = 0; i<_size; i++) { // O(n)
            newArray[i] = std::move(array[i]);
        }
        if (array != nullptr) {delete [] array;}
        array = newArray;
        _capacity *=2;
    }

public:
    Vector() noexcept {
        array     = nullptr;
        _capacity = 0;
        _size     = 0;
    }
    Vector(size_t count, const T& value) { //O(count)
        array = new T[count];
        for (size_t i = 0; i < count; i++) {
            array[i] = value;
        }

        _capacity = count;
        _size     = count;
    }
    explicit Vector(size_t count) { // O(count)
        array = new T[count];
        for (size_t i = 0; i < count; i++) {
            array[i] = T();
        }

        _capacity = count;
        _size     = count;
    }
    Vector(const Vector& other) { //O(other._size)
        this->_capacity = other._capacity;
        this->_size     = other._size;
        this->array     = new T[_capacity];

        for (size_t i=0; i<_size; i++) {
            this->array[i] = other.array[i];
        }
    }
    Vector(Vector&& other) noexcept { // O(1)
        this->_capacity = other._capacity;
        this->_size     = other._size;
        this->array     = other.array;

        other._capacity = 0;
        other._size     = 0;
        other.array     = nullptr;
    }

    ~Vector() { // O(1)
        delete [] array;
        array     = nullptr;
        _capacity = 0;
        _size     = 0;
    }

    Vector& operator=(const Vector& other) { //O(other._size)
        if (this != &other) {
            delete [] array;
            _capacity = other._capacity;
            _size     = other._size;
            array     = new T[_capacity];

            for (size_t i=0; i < this->_size; i++){
                array[i] = other.array[i];
            }
        }
        return *this;
    }
    Vector& operator=(Vector&& other) noexcept { // O(1)
        if (this != &other) {
            delete [] array;
            array     = other.array;
            _capacity = other._capacity;
            _size     = other._size;

            other.array     = nullptr;
            other._capacity = 0;
            other._size     = 0;
        }
        return *this;
    }

    iterator begin() noexcept { // O(1)
        iterator p(array);
        return p;
    }
    iterator end() noexcept { // O(1)
        iterator p(array+_size);
        return p;
    }

    [[nodiscard]] bool empty() const noexcept {return (_size == 0);} // O(1)
    size_t size() const noexcept {return _size;} // O(1)
    size_t capacity() const noexcept {return _capacity;} // O(1)
 
    T& at(size_t pos) { // O(1)
        if (pos >= _size) {throw std::out_of_range("");}
        else {return array[pos];}
    }
    const T& at(size_t pos) const { // O(1)
        if (pos >= _size) {throw std::out_of_range("");}
        else {return array[pos];}
    }
    T& operator[](size_t pos) { // O(1)
        return array[pos];
    }
    const T& operator[](size_t pos) const { // O(1)
        return array[pos];
    }
    T& front() { // O(1)
        return array[0];
    }
    const T& front() const { // O(1)
        return array[0];
    }
    T& back() { // O(1)
        return array[_size-1];
    }
    const T& back() const { // O(1)
        return array[_size-1];
    }

    void push_back(const T& value) {
        if (array == nullptr) {
            _size     = 1;
            _capacity = 1;
            array = new T[1] {value};
        }
        else{
            if (_size >= _capacity) {grow();} // O(n) if grow, otherwise average case O(1)
            array[_size] = value;
            _size++;
        }
    }
    void push_back(T&& value) {
        if (array == nullptr) {
            _size     = 1;
            _capacity = 1;
            array = new T[1];
            array[0] = std::move(value);
        }
        else {
            if (_size >= _capacity) {grow();} // O(n) if grow, otherwise average case O(1)
            array[_size] = std::move(value);
            _size++;
        }
    }
    void pop_back() {_size--;}// O(1)

    iterator insert(iterator pos, const T& value) {
        size_t index = pos-begin();
        if (_size >= _capacity) {grow();}
        for (size_t i = _size; i >= index; i--) {
            array[i+1] = std::move(array[i]);
        }
        array[index] = value;
        _size++;
        return begin()+index;
    }
    iterator insert(iterator pos, T&& value) {
        size_t index = pos - begin();
        if (_size >= _capacity) {grow();}
        for (size_t i = _size; i >= index; i--) {
            array[i+1] = std::move(array[i]);
        }
        array[index] = std::move(value);
        _size++;
        return begin()+index;
    }
    iterator insert(iterator pos, size_t count, const T& value) {
        size_t index = pos -begin();
        while(_size+count >= _capacity) {grow();}
        for (size_t i = _size+count-1; i>= index+count; i--){
            array[i] = array[i-count];
        }
        for (size_t j = index; j <index+count; j++) {
            array[j] = value;
        }
        _size += count;
        return begin()+index;
    }
    iterator erase(iterator pos) {
        size_t index = pos-begin();
        for (size_t i = index; i < _size-1; i++) {
            array[i] = std::move(array[i+1]);
        }
        _size--;
        return begin()+index;
    }
    iterator erase(iterator first, iterator last) {
        size_t index1 = first-begin();
        size_t index2 = last-begin();
        size_t diff = index2-index1;
        size_t temp = index1;
        
        for (size_t i = index2; i <_size; i++) {
            array[temp] = std::move(array[i]);
            temp++;
        }

        _size -= diff;
        return begin()+index1;
    }

    class iterator {
    public:
        using iterator_category = std::random_access_iterator_tag;
        using value_type        = T;
        using difference_type   = ptrdiff_t;
        using pointer           = T*;
        using reference         = T&;
    private:
        // Points to some element in the vector (or nullptr)
        T* _ptr;

    public:
        iterator() {_ptr = nullptr; }
        explicit iterator(T* ptr) {_ptr = ptr;}

        // This assignment operator is done for you, please do not add more
        iterator& operator=(const iterator&) noexcept = default;

        [[nodiscard]] reference operator*() const noexcept {return *_ptr;}
        [[nodiscard]] pointer operator->() const noexcept {return _ptr;}

        // Prefix Increment: ++a
        iterator& operator++() noexcept {
            ++_ptr;
            return *this;
        }
        // Postfix Increment: a++
        iterator operator++(int) noexcept {
            iterator p(this->_ptr);
            ++(this->_ptr);
            return p;
        }
        // Prefix Decrement: --a
        iterator& operator--() noexcept {
            --_ptr;
            return *this;
        }
        // Postfix Decrement: a--
        iterator operator--(int) noexcept {
            iterator p(this->_ptr);
            --(this->_ptr);
            return p;
        }

        iterator& operator+=(difference_type offset) noexcept {
            _ptr += offset;
            return *this;
        }
        [[nodiscard]] iterator operator+(difference_type offset) const noexcept {
            iterator foo (this->_ptr + offset);
            return foo;
        }
        
        iterator& operator-=(difference_type offset) noexcept {
            _ptr -= offset;
            return *this;
        }
        [[nodiscard]] iterator operator-(difference_type offset) const noexcept {
            iterator foo (this->_ptr - offset);
            return foo;
        }
        [[nodiscard]] difference_type operator-(const iterator& rhs) const noexcept {
            difference_type dif = this->_ptr - (rhs._ptr);
            return dif;
        }

        [[nodiscard]] reference operator[](difference_type offset) const noexcept {
            return (*(this->_ptr + offset));
        }

        [[nodiscard]] bool operator==(const iterator& rhs) const noexcept {
            return (this->_ptr == rhs._ptr);
        }
        [[nodiscard]] bool operator!=(const iterator& rhs) const noexcept {
            return (this->_ptr != rhs._ptr);
        }
        [[nodiscard]] bool operator<(const iterator& rhs) const noexcept {
            return (this->_ptr < rhs._ptr);
        }
        [[nodiscard]] bool operator>(const iterator& rhs) const noexcept {
            return (this->_ptr > rhs._ptr);
        }
        [[nodiscard]] bool operator<=(const iterator& rhs) const noexcept {
            return (this->_ptr <= rhs._ptr);
        }
        [[nodiscard]] bool operator>=(const iterator& rhs) const noexcept {
            return (this->_ptr >= rhs._ptr);
        }
    };


    void clear() noexcept {_size = 0;}
};

// This ensures at compile time that the deduced argument _Iterator is a Vector<T>::iterator
// There is no way we know of to back-substitute template <typename T> for external functions
// because it leads to a non-deduced context
namespace {
    template <typename _Iterator>
    using is_vector_iterator = std::is_same<typename Vector<typename _Iterator::value_type>::iterator, _Iterator>;
}

template <typename _Iterator, bool _enable = is_vector_iterator<_Iterator>::value>
[[nodiscard]] _Iterator operator+(typename _Iterator::difference_type offset, _Iterator const& iterator) noexcept {
    _Iterator copy = iterator+offset;
    return copy;
}

#endif
