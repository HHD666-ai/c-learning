#include <iostream>
#include <memory>
#include <type_traits>

class Score {
public:
    explicit Score(int value = 0) : value_(0)
    {
        set(value);
    }

    ~Score() = default;
    Score(const Score&) = default;
    Score& operator=(const Score&) = default;

    Score& set(int value)
    {
        if (value >= 0 && value <= 100)
            this->value_ = value;
        return *this;
    }

    int value() const
    {
        return value_;
    }

    Score* operator&() noexcept
    {
        return this;
    }

    const Score* operator&() const noexcept
    {
        return this;
    }

private:
    int value_;
};

int main()
{
    Score first;
    first.set(70).set(85);
    Score second(first);
    Score third(90);
    third = second;
    const Score fixed(95);
    static_assert(std::is_same<decltype(&fixed), const Score*>::value,
                  "address of const Score");
    std::cout << first.value() << ' ' << third.value() << ' '
              << fixed.value() << '\n';
    std::cout << std::boolalpha << (&fixed == std::addressof(fixed)) << '\n';
}
