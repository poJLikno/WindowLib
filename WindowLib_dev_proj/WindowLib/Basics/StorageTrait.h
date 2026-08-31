#ifndef WINDOWLIB_STORAGE_TRAIT_H_
#define WINDOWLIB_STORAGE_TRAIT_H_

template <class T>
class Storage
{
private:
    std::vector<T *> storage_;

protected:
    Storage() = default;

public:
    /* [No copy/move] */
    Storage &operator=(Storage &&) noexcept = delete;

    ~Storage() noexcept {
        Unlink();
    }

    auto &GetStorage() {
        return storage_;
    }

    void Append(T *obj_ptr) {
        storage_.push_back(obj_ptr);
    }

    void Remove(T *obj_ptr) {
        std::erase_if(storage_, [obj_ptr](const T *ptr_from_storage) { return obj_ptr == ptr_from_storage; });
    }

    void Unlink() noexcept {
        for (auto it = storage_.begin(); it != storage_.end(); it = storage_.begin()) {
            (*it)->Destroy();
        }
    }
};

#endif /* WINDOWLIB_STORAGE_TRAIT_H_ */
