//
// Created by user on 02.12.2025.
//

#ifndef LAB3_V3_MY_HASH_TABLE_H
#define LAB3_V3_MY_HASH_TABLE_H


#include "vector.h"
#include<string>



namespace  MyContainers {
    template<typename K, typename V>
struct pair {
        K first;
        V second;
        pair(const K& k, const V& v) : first(k), second(v) {}
        pair(K&& k, V&& v) : first(std::move(k)), second(std::move(v)) {}
        pair(const pair& other) : first(other.first), second(other.second) {}
        pair(pair&& other) noexcept : first(std::move(other.first)), second(std::move(other.second)) {}
        bool operator== (const pair& other) const {
            return first == other.first && second == other.second;
        }
    };

    template<typename T>
    struct Hash {
        size_t operator()(const T& key) const {
            return static_cast<size_t>(key);
        }
    };

    template<>
    struct Hash<std::string> {
        size_t operator()(const std::string& str) const {
            size_t hash = 5381;
            for (char c : str) {
                hash = ((hash<<5)+hash)+static_cast<unsigned char>(c);
            }
            return hash;
        }
    };

    template<typename Key, typename Value, typename Hash = Hash<Key>>
    class unordered_map {
    private:
        struct Node {
            pair<const Key, Value> data;
            Node* next;

            template<typename K, typename V>
            Node(const K& k, const V& v)
                : data(k, v), next(nullptr) {}

            template<typename K, typename V>
            Node(K&& k, V&& v)
                : data(std::forward<K>(k), std::forward<V>(v)), next(nullptr) {}
            ~Node() {
                delete next;

            }
        };
        vector<Node*> flat_storage;
        vector<Node*> buckets;
        size_t item_count=0;
        static constexpr double MAX_LOAD_FACTOR = 1.0;
        Hash hash_function;

        size_t hash(const Key& key) const {
            size_t size = buckets.size();
            return size > 0 ? (hash_function(key) % size) : 0;
        }

        [[nodiscard]] double load_factor_() const {
            size_t sz = buckets.size();
            return sz > 0 ? (item_count / static_cast<double>(sz)) : 0.0;
        }

        void rebuild_flat_storage() {
            flat_storage.clear();
            flat_storage.reserve(item_count);
            for (size_t i = 0; i < buckets.size(); ++i) {
                Node* p = buckets[i];
                while (p) {
                    flat_storage.push_back(p);
                    p = p->next;
                }
            }
        }
        size_t find_flat_index(Node* node) const {
            for (size_t i = 0; i<flat_storage.size(); ++i) {
                if (flat_storage[i] == node) return i;
            }
            return flat_storage.size();
        }
        size_t find_flat_index(const Node* node) const {
            for (size_t i = 0; i<flat_storage.size(); ++i) {
                if (flat_storage[i] == node) return i;
            }
            return flat_storage.size();
        }
    public:
        class random_access_iterator;
        class const_random_access_iterator;
        using iterator = random_access_iterator;
        using const_iterator = const_random_access_iterator;

        unordered_map() : item_count(0) {
            buckets.resize(16);
            for (size_t i = 0; i < buckets.size(); ++i) {
                buckets[i] = nullptr;
            }
        }

        explicit unordered_map(size_t initial_size) : item_count(0) {
            buckets.resize(initial_size > 0 ? initial_size : 16);
            for (size_t i = 0; i < initial_size; ++i) {
                buckets.push_back(nullptr);
            }
        }

        ~unordered_map() {
            clear();
        }

        unordered_map(const unordered_map&) = delete;
        unordered_map& operator=(const unordered_map&) = delete;

        unordered_map(unordered_map&& other) noexcept
        : buckets(std::move(other.buckets)), item_count(other.item_count), hash_function(std::move(other.hash_function)) {
            other.item_count = 0;
        }

        unordered_map& operator=(unordered_map&& other) noexcept {
            std::swap(buckets, other.buckets);
            std::swap(item_count, other.item_count);
            std::swap(hash_function, other.hash_function);
            return *this;
        }

        template<typename K, typename V>
        pair<random_access_iterator, bool> insert(K&& k, V&& v) {
            if (load_factor()>MAX_LOAD_FACTOR) {
                rehash(buckets.size()*2);
            }

            size_t index = hash(k);
            Node* current = buckets[index];
            while (current) {
                if (current->data.first == k) {
                   return {random_access_iterator(this, find_flat_index(current)), false};
                }
                current = current->next;
            }
            Node* new_node = new Node(std::forward<K>(k), std::forward<V>(v));
            new_node->next = buckets[index];
            buckets[index] = new_node;
            ++item_count;

            flat_storage.push_back(new_node);

            if (flat_storage.empty()) {
                return {end(), true};
            } else {
                return {random_access_iterator(this, flat_storage.size() - 1), true};
            }
        }

        template<typename... Args>
        pair<random_access_iterator, bool> emplace(Args&&... args) {
            pair<const Key, Value> p(std::forward<Args>(args)...);
            return insert(std::move(p.first), std::move(p.second));
        }

        bool contains(const Key& key) const {
            size_t sz = buckets.size();
            if (sz == 0) {
                return false;
            }

            size_t index = hash(key);

            const Node* current = buckets[index];
            while (current) {
                if (current->data.first == key) {
                    return true;
                }
                current = current->next;
            }

            return false;
        }

        random_access_iterator find(const Key& key) {
            size_t index = hash(key);
            Node* current=buckets[index];
            while (current) {
                if (current->data.first == key) {
                    return random_access_iterator(this, find_flat_index(current));
                }
                current = current->next;
            }
            return end();
        }

        const_random_access_iterator find(const Key& key) const {
            size_t index = hash(key);
            const Node* current=buckets[index];
            while (current) {
                if (current->data.first == key) {
                    return const_random_access_iterator(this, find_flat_index(current));
                }
                current = current->next;
            }
            return end();
        }

        bool erase(const Key& key) {
            size_t index = hash(key);
            if (!buckets[index]) return false;

            if (buckets[index]->data.first == key) {
                Node* temp = buckets[index];
                buckets[index] = temp->next;
                remove_from_flat_storage(temp);
                temp->next = nullptr;
                delete temp;
                item_count--;
                return true;
            }
            Node* prev = buckets[index];
            Node* current = buckets[index]->next;
            while (current) {
                if (current->data.first == key){
                    prev->next = current->next;
                    remove_from_flat_storage(current);
                    current->next = nullptr;
                    delete current;
                    item_count--;
                    return true;
                }
                prev = current;
                current = current->next;
            }
            return false;
        }
        void remove_from_flat_storage(Node* node) {
            for (size_t i = 0; i < flat_storage.size(); ++i) {
                if (flat_storage[i] == node) {
                    if (i != flat_storage.size() - 1) {
                        flat_storage[i] = flat_storage.back();
                    }
                    flat_storage.pop_back();
                    break;
                }
            }
        }

        void clear() {
            for (size_t i=0; i<buckets.size(); ++i) {
                delete buckets[i];
                buckets[i] = nullptr;
            }
            flat_storage.clear();
            item_count = 0;
        }

        [[nodiscard]] size_t size() const {return item_count;}
        [[nodiscard]] bool empty() const {return item_count == 0;}
        [[nodiscard]] double load_factor() const {return load_factor_();}
        [[nodiscard]] size_t  bucket_count() const {return buckets.size();}

   class random_access_iterator {
        private:
            unordered_map* table_;
            size_t flat_index_;

        public:
            using iterator_category = std::random_access_iterator_tag;
            using value_type = pair<const Key, Value>;
            using difference_type = std::ptrdiff_t;
            using pointer = value_type*;
            using reference = value_type&;

            random_access_iterator() : table_(nullptr), flat_index_(0) {}

            random_access_iterator(unordered_map* t, size_t index)
                : table_(t), flat_index_(index) {}

            reference operator*() const {
                if (!table_ || flat_index_ >= table_->flat_storage.size()) {
                    throw std::out_of_range("Dereferencing invalid iterator");
                }
                return table_->flat_storage[flat_index_]->data;
            }

            pointer operator->() const {
                return &(**this);
            }

            random_access_iterator& operator++() {
                ++flat_index_;
                return *this;
            }

            random_access_iterator operator++(int) {
                random_access_iterator temp = *this;
                ++(*this);
                return temp;
            }

            random_access_iterator& operator--() {
                --flat_index_;
                return *this;
            }

            random_access_iterator operator--(int) {
                random_access_iterator temp = *this;
                --(*this);
                return temp;
            }

            random_access_iterator& operator+=(difference_type n) {
                flat_index_ += static_cast<size_t>(n);
                return *this;
            }

            random_access_iterator& operator-=(difference_type n) {
                flat_index_ -= static_cast<size_t>(n);
                return *this;
            }

            random_access_iterator operator+(difference_type n) const {
                random_access_iterator temp = *this;
                return temp += n;
            }

            friend random_access_iterator operator+ (difference_type n, const random_access_iterator& it) {
                return it+n;
            }

            random_access_iterator operator-(difference_type n) const {
                random_access_iterator temp = *this;
                return temp -= n;
            }

            difference_type operator-(const random_access_iterator& other) const {
                return static_cast<difference_type>(flat_index_) -
                       static_cast<difference_type>(other.flat_index_);
            }

            reference operator[](difference_type n) const {
                return *(*this + n);
            }

            bool operator==(const random_access_iterator& other) const {
                return table_ == other.table_ && flat_index_ == other.flat_index_;
            }

            bool operator!=(const random_access_iterator& other) const {
                return !(*this == other);
            }

            bool operator<(const random_access_iterator& other) const {
                return flat_index_ < other.flat_index_;
            }

            bool operator<=(const random_access_iterator& other) const {
                return flat_index_ <= other.flat_index_;
            }

            bool operator>(const random_access_iterator& other) const {
                return flat_index_ > other.flat_index_;
            }

            bool operator>=(const random_access_iterator& other) const {
                return flat_index_ >= other.flat_index_;
            }
        };
        random_access_iterator begin() {
            return random_access_iterator(this, 0);
        }

        random_access_iterator end() {
            return random_access_iterator(this, flat_storage.size());
        }
        pair<random_access_iterator, random_access_iterator> get_chunk(size_t total_parts, size_t part_index) {
            if (total_parts == 0 || part_index >= total_parts) {
                return {end(), end()};
            }

            size_t total = flat_storage.size();
            size_t chunk_size = total / total_parts;
            size_t start = part_index * chunk_size;
            size_t end_i = (part_index == total_parts - 1) ? total : start + chunk_size;

            return {random_access_iterator(this, start),
                    random_access_iterator(this, end_i)};
        }


         class const_random_access_iterator {
        private:
            const unordered_map* table_;
            size_t flat_index_;

        public:
            using iterator_category = std::random_access_iterator_tag;
            using value_type = const pair<const Key, Value>;
            using difference_type = std::ptrdiff_t;
            using pointer = const value_type*;
            using reference = const value_type&;

            const_random_access_iterator() : table_(nullptr), flat_index_(0) {}

            const_random_access_iterator(const unordered_map* t, size_t index)
                : table_(t), flat_index_(index) {}

            // Конструктор конвертации из non-const версии
            const_random_access_iterator(const random_access_iterator& it)
                : table_(it.table_), flat_index_(it.flat_index_) {}

            reference operator*() const {
                if (!table_ || flat_index_ >= table_->flat_storage.size()) {
                    throw std::out_of_range("Dereferencing invalid iterator");
                }
                return table_->flat_storage[flat_index_]->data;
            }

            pointer operator->() const {
                return &(**this);
            }

            const_random_access_iterator& operator++() {
                ++flat_index_;
                return *this;
            }

            const_random_access_iterator operator++(int) {
                const_random_access_iterator temp = *this;
                ++(*this);
                return temp;
            }

            const_random_access_iterator& operator--() {
                --flat_index_;
                return *this;
            }

            const_random_access_iterator operator--(int) {
                const_random_access_iterator temp = *this;
                --(*this);
                return temp;
            }

            const_random_access_iterator& operator+=(difference_type n) {
                flat_index_ += static_cast<size_t>(n);
                return *this;
            }

            const_random_access_iterator& operator-=(difference_type n) {
                flat_index_ -= static_cast<size_t>(n);
                return *this;
            }

            const_random_access_iterator operator+(difference_type n) const {
                const_random_access_iterator temp = *this;
                return temp += n;
            }

            const_random_access_iterator operator-(difference_type n) const {
                const_random_access_iterator temp = *this;
                return temp -= n;
            }

            difference_type operator-(const const_random_access_iterator& other) const {
                return static_cast<difference_type>(flat_index_) -
                       static_cast<difference_type>(other.flat_index_);
            }

            reference operator[](difference_type n) const {
                return *(*this + n);
            }

            bool operator==(const const_random_access_iterator& other) const {
                return table_ == other.table_ && flat_index_ == other.flat_index_;
            }

            bool operator!=(const const_random_access_iterator& other) const {
                return !(*this == other);
            }

            bool operator<(const const_random_access_iterator& other) const {
                return flat_index_ < other.flat_index_;
            }

            bool operator<=(const const_random_access_iterator& other) const {
                return flat_index_ <= other.flat_index_;
            }

            bool operator>(const const_random_access_iterator& other) const {
                return flat_index_ > other.flat_index_;
            }

            bool operator>=(const const_random_access_iterator& other) const {
                return flat_index_ >= other.flat_index_;
            }
        };

        const_random_access_iterator begin() const {
            return const_random_access_iterator(this, 0);
        }

        const_random_access_iterator end() const {
            return const_random_access_iterator(this, flat_storage.size());
        }

        const_random_access_iterator cbegin() const {
            return begin();
        }
        const_random_access_iterator cend() const {
            return end();
        }


    private:
        void rehash(size_t new_capacity);
    };

    template<typename Key, typename Value, typename Hash>
    void unordered_map<Key, Value, Hash>::rehash(size_t new_capacity) {
        if (new_capacity <= buckets.size()) {
            return;
        }

        vector<Node*> new_buckets(new_capacity);

        for (size_t i=0; i<buckets.size(); ++i) {
            Node* current = buckets[i];
            while (current) {
                Node* next = current->next;
                size_t index = hash_function(current->data.first)% new_capacity;
                current->next = new_buckets[index];
                new_buckets[index] = current;
                current = next;
            }
            buckets[i] = nullptr;
        }
        buckets = std::move(new_buckets);
        rebuild_flat_storage();
    }


}

namespace MyContainers {
    // Проверяем, что итератор удовлетворяет требованиям
    template<typename Key, typename Value, typename HashFunc>
    void check_iterators() {
        using Map = unordered_map<Key, Value, HashFunc>;
        using Iter = typename Map::iterator;

        static_assert(std::random_access_iterator<Iter>,
                     "Iterator must satisfy random_access_iterator concept");

        static_assert(std::forward_iterator<Iter>,
                     "Iterator must be at least forward iterator");

        static_assert(std::copyable<Iter>,
                     "Iterator must be copyable");
    }
}

#endif //LAB3_V3_MY_HASH_TABLE_H