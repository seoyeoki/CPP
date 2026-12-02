#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include <iostream>
#include <string>

// "[expect]" 줄에 적은 기대 동작과 바로 아래의 실제 출력을 비교한다.

static void title(const std::string &text)
{
    std::cout << std::endl << "===== " << text << " =====" << std::endl;
}

static void expect(const std::string &text)
{
    std::cout << "[expect] " << text << std::endl;
}

int main(void)
{
    title("Animal is abstract, Dog and Cat work as before");

    // Animal animal;            // 주석을 풀면 컴파일 에러 (Animal은 추상 클래스)
    // Animal *p = new Animal(); // 이것도 컴파일 에러

    const int N = 6;
    Animal *animals[N];

    expect("each Dog / Cat: Animal -> Brain -> Dog / Cat constructors");
    for (int i = 0; i < N; i++)
    {
        if (i < N / 2)
            animals[i] = new Dog();
        else
            animals[i] = new Cat();
    }

    expect("sounds: three dogs, then three cats");
    for (int i = 0; i < N; i++)
        animals[i]->makeSound();

    expect("delete through Animal*: Dog / Cat -> Brain -> Animal destructors");
    for (int i = 0; i < N; i++)
        delete animals[i];

    return 0;
}
