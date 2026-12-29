#ifndef DYNAMIC_LIST_HPP
#define DYNAMIC_LIST_HPP

template <typename T>
class DynamicList {
public:
    struct Item {
        T value;
        Item* next;
    };

    DynamicList() = default;
    ~DynamicList();

    DynamicList(const DynamicList&) = delete;
    DynamicList& operator=(const DynamicList&) = delete;

    void pushBack(const T& value);
    int size() const;
    bool isEmpty() const;
    Item* head() const;
    void clear();
    Item* RemoveFirst();  

    template <typename Pred>
    bool removeFirstIf(Pred pred);

private:
    Item* head_ = nullptr;
    Item* tail_ = nullptr;
    int size_ = 0;
};

template <typename T>
DynamicList<T>::~DynamicList() {
    clear();
}

template <typename T>
void DynamicList<T>::pushBack(const T& value) {
    Item* newItem = new Item{value, nullptr};
    if (head_ == nullptr) {
        head_ = newItem;
        tail_ = newItem;
    } else {
        tail_->next = newItem;
        tail_ = newItem;
    }
    ++size_;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::RemoveFirst() {
    Item* ans=this->head_;
    this->head_=this->head_->next;
    this->size_--;
    return ans;
}

template <typename T>
int DynamicList<T>::size() const {
    return size_;
}

template <typename T>
bool DynamicList<T>::isEmpty() const {
    return size_ == 0;
}

template <typename T>
typename DynamicList<T>::Item* DynamicList<T>::head() const {
    return head_;
}

template <typename T>
void DynamicList<T>::clear() {
    Item* curr = head_;
    while (curr != nullptr) {
        Item* next = curr->next;
        delete curr;
        curr = next;
    }
    head_ = nullptr;
    tail_ = nullptr;
    size_ = 0;
}

template <typename T>
template <typename Pred>
bool DynamicList<T>::removeFirstIf(Pred pred) {
    Item* curr = head_;
    Item* prev = nullptr;

    while (curr != nullptr) {
        if (pred(curr->value)) {
            if (prev == nullptr) {
                head_ = curr->next;
                if (head_ == nullptr) {
                    tail_ = nullptr;
                }
            } else {
                prev->next = curr->next;
                if (curr == tail_) {
                    tail_ = prev;
                }
            }
            delete curr;
            --size_;
            return true;
        }
        prev = curr;
        curr = curr->next;
    }
    return false;
}

#endif