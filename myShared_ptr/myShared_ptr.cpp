#include <iostream>
#include <atomic>
#include <functional>
#include <utility>

// 1. 控制块，所有智能指针共享
struct ControlBlock {
    std::atomic<long> strong_count;         // 强引用计数：决定对象的生存
    std::atomic<long> weak_count;           // 弱引用计数：决定控制块的存活
    std::function<void(void*)> deleter;     // 删除前，支持自定义
    
    ControlBlock(void* ptr, std::function<void(void*)> del) : strong_count(1), weak_count(0), deleter(del) {}
};

template <typename T>
class myShared_ptr {
    T *ptr_;
    ControlBlock *ctrl_;

    // 内部释放逻辑：强引用计数归零时释放对象；weak_count 归0释放控制块
    void release() noexcept {
        if (ctrl_ && --ctrl_->strong_count == 0) {
            ctrl_->deleter(ptr_);           // 销毁对象
            if (ctrl_->weak_count == 0) {
                delete ctrl_;               // 强弱引用计数都为0则销毁控制块
            }
        }
    }

public:
    // 默认构造
    myShared_ptr() noexcept : ptr_(nullptr), ctrl_(nullptr) {}

    // raw pointer constructor(注意explicit 防隐式转换)
    explicit myShared_ptr(T *p) : ptr_(p), ctrl_(nullptr) {
        if (p) {
            // 默认删除器: delete
            ctrl_ = new ControlBlock(p, [](void* ptr){ delete static_cast<T*>(ptr); });
        }
    }

    // 自定义删除器构造
    template <typename Deleter>
    myShared_ptr(T *p, Deleter del) : ptr_(p), ctrl_(nullptr) {
        if (p) {
            ctrl_ = new ControlBlock(p, [del](void* ptr){ del(static_cast<T*>(ptr)); }) // 值捕获del
        }
    }

    // 拷贝构造：共享所有权，强引用 +1
    myShared_ptr(const myShared_ptr &other) noexcept : ptr_(other.ptr_), ctrl_(other.ctrl_) {
        if (ctrl_) {
            ++ctrl_->strong_count;
        }
    }

    // 移动构造：转移所有权，不需要改变引用计数
    myShared_ptr(myShared_ptr &&other) noexcept : ptr_(other.ptr_), ctrl_(other.ctrl_) {
        other.ptr_ = nullptr;
        other.ctrl_ = nullptr;
    }

    // 拷贝赋值：先给自己加引用，再释放原有的，防止自己给自己赋值时候崩溃
    myShared_ptr &operator=(const myShared_ptr &other) noexcept {
        if (this != &other) {
            myShared_ptr tmp(other);    // 临时对象接管，s_c+1, 此时tmp 和 other指向新资源，s_c 是2
            swap(tmp);  // 交换后，tmp析构会释放原有资源，因为旧资源的 s_c 是1，换给 tmp，出作用域 tmp s_c 减少为0被销毁
                        // 此时，this 和 other 共同指向新资源，强引用计数为 2
        }
        return *this;
    }

    // 移动赋值
    myShared_ptr &operator=(myShared_ptr &&other) noexcept {
        if (this != &other) {
            myShared_ptr tmp(std::move(other));     // tmp 直接把 other（也就是 b）的底层指针抢过来，然后把 b 的指针置空（nullptr）
            swap(tmp);  // 指针互换，但总计数依然没变。资源B 的强引用计数还是 1（在共享指针 a 手里），A 的计数还是 1（在 tmp 手里）。
        }
        return *this;
    }

    // 析构函数
    ~myShared_ptr() {
        release();
    }

    // 释放当前管理的对象，接管新指针
    void reset(T *p = nullptr) {
        myShared_ptr tmp(p);
        swap(tmp);
    }

    // 交换
    void swap(myShared_ptr &other) noexcept {
        std::swap(ptr_, other.ptr_);
        std::swap(ctrl_, other.ctrl_);
    }

    // 获取原始指针
    T *get() const noexcept { return ptr_; }

    // 查看强引用计数（调试用）
    long use_count() const noexcept { return ctrl_ ? ctrl_->strong_count.load() : 0; }

    // 重载操作符
    T &operator*() const noexcept { return *ptr_; }
    T* operator->() const noexcept { return ptr_; }

    // 布尔转换，用 if(ptr)
    explicit operator bool() const noexcept { return ptr_ != nullptr; }
};

// make_shared
template <typename T, typename... Args>
myShared_ptr<T> make_my_shared(Args&&... args) {
    T *raw_ptr = new T(std::forward<Args>(args)...);
    return myShared_ptr<T>(raw_ptr);
}