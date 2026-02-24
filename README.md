# patterns_LAB3

Демонстрация 10 паттернов проектирования GoF в C++ (самая полная версия)
Это максимально полная учебная программа, в которой в рамках одной небольшой графической системы одновременно и гармонично реализованы 10 классических паттернов GoF:

Порождающие: Prototype, Singleton, Abstract Factory;
Структурные: Adapter, Composite, Decorator, Facade;
Поведенческие: Visitor, Chain of Responsibility, Observer;

Программа моделирует работу с графическими примитивами (точка, круг, треугольник), позволяет строить сцену через мини-DSL, экспортировать её в XML и обрабатывать события мыши.
Написана на чистом C++11/14, Qt используется только для QCoreApplication.

Ключевые особенности реализации:

Мини-DSL через строку: "P 10,20; C 50,50,25; T 0,0,100,0,50,80; F"
Visitor корректно работает с Composite и Decorator (рекурсивный обход)
Chain of Responsibility + Observer — классическая обработка событий мыши
Все классы поддерживают Prototype (включая адаптер и декоратор)
Добавлены геттеры специально для Visitor
Полное управление памятью, правильное удаление объектов

Пример вывода программы:

textFacade query-string: P 10,20; C 50,50,25; T 0,0,100,0,50,80; F

=== What the scene contains ===
Color Point (10, 20)
Color Circle (50,50) r=25
Color Third-Party Triangle (0,0) (100,0) (50,80)
   >>> This graphic object is filled! <<<

=== Visitor (XML export) ===
<Scene>
  <Point x="10" y="20" color="true"/>
  <Circle cx="50" cy="50" r="25" color="true"/>
  <FilledDecorator>
    <Triangle x1="0" y1="0" x2="100" y2="0" x3="50" y3="80" color="true"/>
  </FilledDecorator>
</Scene>

=== Chain of Responsibility + Observer ===
[Chain] Button 'OK' handled click at (25,30)
[Observer] Event activate: click (25,30)
