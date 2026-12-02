#include "Animal.hpp"
#include "Dog.hpp"
#include "Cat.hpp"
#include "WrongAnimal.hpp"
#include "WrongCat.hpp"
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

static void testSubject(void)
{
    title("subject example (virtual makeSound)");

    expect("constructors: Animal / Animal+Dog / Animal+Cat");
    const Animal *meta = new Animal();
    const Animal *j = new Dog();
    const Animal *i = new Cat();

    expect("types: Dog, Cat");
    std::cout << j->getType() << " " << std::endl;
    std::cout << i->getType() << " " << std::endl;

    expect("sounds: the cat, the dog and the animal sound");
    i->makeSound();
    j->makeSound();
    meta->makeSound();

    expect("delete through Animal*: Animal / Dog+Animal / Cat+Animal destructors");
    delete meta;
    delete j;
    delete i;
}

static void testCopies(void)
{
    title("copy and assignment");

    expect("copy constructors: Animal copy, then Dog copy");
    Dog dog;
    Dog dogCopy(dog);
    dogCopy.makeSound();

    expect("the copy and the assigned animal keep the type 'Custom'");
    Animal original("Custom");
    Animal copy(original);
    Animal assigned;
    assigned = original;
    std::cout << copy.getType() << " " << assigned.getType() << std::endl;

    expect("destroyed in reverse order");
}

static void testWrong(void)
{
    title("WrongAnimal / WrongCat (makeSound is NOT virtual)");

    expect("constructors: WrongAnimal / WrongAnimal+WrongCat");
    const WrongAnimal *wrongMeta = new WrongAnimal();
    const WrongAnimal *wrongCat = new WrongCat();

    expect("types: WrongAnimal, WrongCat");
    std::cout << wrongMeta->getType() << " " << std::endl;
    std::cout << wrongCat->getType() << " " << std::endl;

    expect("through WrongAnimal*: both use the WrongAnimal sound, not the cat's");
    wrongMeta->makeSound();
    wrongCat->makeSound();

    {
        expect("through a WrongCat object: the WrongCat sound");
        WrongCat directCat;
        directCat.makeSound();
        expect("WrongCat destructor, then WrongAnimal destructor");
    }

    // WrongAnimal의 소멸자는 virtual이 아니다.
    // 비교를 위해 보여 줄 뿐, 이렇게 지우는 것은 정의되지 않은 동작이다.
    expect("delete through WrongAnimal*: only the WrongAnimal destructor runs, WrongCat's is skipped");
    delete wrongMeta;
    delete wrongCat;
}

int main(void)
{
    testSubject();
    testCopies();
    testWrong();
    return 0;
}
