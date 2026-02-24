#include <QCoreApplication>
#include <iostream>
#include <vector>
#include <cstddef>
#include <sstream>
#include <string>

// ====================== 1. Prototype ======================
class GraphObject {
protected:
    bool isColored;
public:
    GraphObject(bool colored = true) : isColored(colored) {}
    virtual ~GraphObject() = default;

    virtual GraphObject* clone() const = 0;
    virtual void draw() const = 0;
    virtual size_t memorySize() const = 0;
    bool getColor() const { return isColored; }

    // Visitor
    virtual void accept(class GraphVisitor& visitor) = 0;
};

// ====================== Point ======================
class Point : public GraphObject {
    double x, y;
public:
    Point(double x = 0, double y = 0, bool colored = true)
        : GraphObject(colored), x(x), y(y) {}

    double getX() const { return x; }
    double getY() const { return y; }

    GraphObject* clone() const override { return new Point(*this); }

    void draw() const override {
        std::cout << (isColored ? "Color" : "B/W") << " Point (" << x << ", " << y << ")\n";
    }
    size_t memorySize() const override { return sizeof(Point); }
    void accept(GraphVisitor& visitor) override;
};

// ====================== Line ======================
class Line : public GraphObject {
    double x1, y1, x2, y2;
public:
    Line(double x1=0, double y1=0, double x2=0, double y2=0, bool colored=true)
        : GraphObject(colored), x1(x1), y1(y1), x2(x2), y2(y2) {}

    double getX1() const { return x1; }  double getY1() const { return y1; }
    double getX2() const { return x2; }  double getY2() const { return y2; }

    GraphObject* clone() const override { return new Line(*this); }

    void draw() const override {
        std::cout << (isColored ? "Color" : "B/W") << " Line (" << x1 << "," << y1
                  << ")-(" << x2 << "," << y2 << ")\n";
    }
    size_t memorySize() const override { return sizeof(Line); }
    void accept(GraphVisitor& visitor) override;
};

// ====================== Circle ======================
class Circle : public GraphObject {
    double cx, cy, r;
public:
    Circle(double cx=0, double cy=0, double r=1, bool colored=true)
        : GraphObject(colored), cx(cx), cy(cy), r(r) {}

    double getCx() const { return cx; }
    double getCy() const { return cy; }
    double getR()  const { return r; }

    GraphObject* clone() const override { return new Circle(*this); }

    void draw() const override {
        std::cout << (isColored ? "Color" : "B/W") << " Circle (" << cx << "," << cy << ") r=" << r << "\n";
    }
    size_t memorySize() const override { return sizeof(Circle); }
    void accept(GraphVisitor& visitor) override;
};

// ====================== 2. Singleton ======================
class Scene {
private:
    static Scene* instance;
    std::vector<GraphObject*> objects;
    Scene() = default;
public:
    static Scene* getInstance() {
        if (!instance) instance = new Scene();
        return instance;
    }
    void addObject(GraphObject* obj) {
        if (obj) objects.push_back(obj);
    }
    void drawAll() const {
        std::cout << "=== What the scene contains ===\n";
        for (const auto* obj : objects) obj->draw();
        std::cout << "========================\n\n";
    }
    void clear() {
        for (auto* obj : objects) delete obj;
        objects.clear();
    }

    // Visitor for the entire scene
    void accept(class GraphVisitor& visitor) {
        for (auto* obj : objects) obj->accept(visitor);
    }

    ~Scene() { clear(); }
};
Scene* Scene::instance = nullptr;

// ====================== 3. Abstract Factory ======================
class AbstractGraphFactory {
public:
    virtual ~AbstractGraphFactory() = default;
    virtual GraphObject* createPoint(double x = 0, double y = 0) = 0;
    virtual GraphObject* createLine(double x1=0, double y1=0, double x2=0, double y2=0) = 0;
    virtual GraphObject* createCircle(double cx=0, double cy=0, double r=1) = 0;
};

class ColorGraphFactory : public AbstractGraphFactory {
public:
    GraphObject* createPoint(double x = 0, double y = 0) override {
        auto* p = new Point(x, y, true); Scene::getInstance()->addObject(p); return p;
    }
    GraphObject* createLine(double x1=0, double y1=0, double x2=0, double y2=0) override {
        auto* l = new Line(x1,y1,x2,y2,true); Scene::getInstance()->addObject(l); return l;
    }
    GraphObject* createCircle(double cx=0, double cy=0, double r=1) override {
        auto* c = new Circle(cx,cy,r,true); Scene::getInstance()->addObject(c); return c;
    }
};

// ====================== 4. Making Adapter ======================
class ThirdPartyTriangle {
    double x1,y1,x2,y2,x3,y3;
public:
    ThirdPartyTriangle(double a1=0,double b1=0,double a2=0,double b2=0,double a3=0,double b3=0)
        : x1(a1),y1(b1),x2(a2),y2(b2),x3(a3),y3(b3) {}
    void render() const {
        std::cout << "Third-Party Triangle (" << x1 << "," << y1 << ") (" << x2 << "," << y2
                  << ") (" << x3 << "," << y3 << ")\n";
    }
    double getX1() const { return x1; } double getY1() const { return y1; }
    double getX2() const { return x2; } double getY2() const { return y2; }
    double getX3() const { return x3; } double getY3() const { return y3; }
};

class TriangleAdapter : public GraphObject {
    ThirdPartyTriangle* triangle;
public:
    TriangleAdapter(double x1=0, double y1=0, double x2=0, double y2=0, double x3=0, double y3=0, bool colored=true)
        : GraphObject(colored) {
        triangle = new ThirdPartyTriangle(x1,y1,x2,y2,x3,y3);
    }
    ~TriangleAdapter() override { delete triangle; }

    double getX1() const { return triangle->getX1(); }
    double getY1() const { return triangle->getY1(); }
    double getX2() const { return triangle->getX2(); }
    double getY2() const { return triangle->getY2(); }
    double getX3() const { return triangle->getX3(); }
    double getY3() const { return triangle->getY3(); }

    GraphObject* clone() const override { return new TriangleAdapter(*this); }
    void draw() const override {
        std::cout << (isColored ? "Color" : "B/W") << " ";
        triangle->render();
    }
    size_t memorySize() const override { return sizeof(TriangleAdapter); }
    void accept(GraphVisitor& visitor) override;
};

// ====================== 5. Making Composite ======================
class Composite : public GraphObject {
protected:
    std::vector<GraphObject*> children;
public:
    Composite(bool colored = true) : GraphObject(colored) {}
    ~Composite() override {
        for (auto* child : children) delete child;
    }
    void add(GraphObject* g) { if (g) children.push_back(g); }

    const std::vector<GraphObject*>& getChildren() const { return children; }

    GraphObject* clone() const override {
        auto* copy = new Composite(isColored);
        for (auto* child : children) copy->add(child->clone());
        return copy;
    }
    void draw() const override {
        std::cout << "Composite (contains " << children.size() << " elements):\n";
        for (auto* child : children) child->draw();
    }
    size_t memorySize() const override { return sizeof(Composite); }
    void accept(GraphVisitor& visitor) override;
};

// ====================== 6. Making Decorator ======================
class FilledDecorator : public GraphObject {
protected:
    GraphObject* component;
public:
    FilledDecorator(GraphObject* c)
        : GraphObject(c->getColor()), component(c) {}
    ~FilledDecorator() override { delete component; }

    GraphObject* getComponent() const { return component; }

    GraphObject* clone() const override { return new FilledDecorator(component->clone()); }
    void draw() const override {
        component->draw();
        std::cout << "   >>> This graphic object is filled! <<<\n";
    }
    size_t memorySize() const override { return sizeof(FilledDecorator); }
    void accept(GraphVisitor& visitor) override;
};

// ====================== 7. Making Facade ======================
class GraphicsFacade {
    AbstractGraphFactory* factory;
public:
    GraphicsFacade(AbstractGraphFactory* f) : factory(f) {}

    void buildSceneFromString(const std::string& command) {
        Scene::getInstance()->clear();
        std::istringstream iss(command);
        std::string token;
        GraphObject* pendingTriangle = nullptr;

        while (std::getline(iss, token, ';')) {
            token.erase(0, token.find_first_not_of(" \t"));
            if (token.empty()) continue;

            std::istringstream tss(token);
            char type;
            tss >> type;

            if (type == 'P' || type == 'p') {
                double x, y; char comma;
                tss >> x >> comma >> y;
                factory->createPoint(x, y);
            }
            else if (type == 'C' || type == 'c') {
                double cx, cy, r; char c1, c2;
                tss >> cx >> c1 >> cy >> c2 >> r;
                factory->createCircle(cx, cy, r);
            }
            else if (type == 'T' || type == 't') {
                double x1,y1,x2,y2,x3,y3; char c1,c2,c3,c4,c5;
                tss >> x1 >> c1 >> y1 >> c2 >> x2 >> c3 >> y2 >> c4 >> x3 >> c5 >> y3;
                pendingTriangle = new TriangleAdapter(x1,y1,x2,y2,x3,y3,true);
            }
            else if (type == 'F' || type == 'f') {
                if (pendingTriangle) {
                    GraphObject* filled = new FilledDecorator(pendingTriangle);
                    Scene::getInstance()->addObject(filled);
                    pendingTriangle = nullptr;
                }
            }
        }
        if (pendingTriangle) Scene::getInstance()->addObject(pendingTriangle);
    }
};

// ====================== 8. Making Visitor ======================
class GraphVisitor {
public:
    virtual ~GraphVisitor() = default;
    virtual void visitPoint(Point* p) = 0;
    virtual void visitLine(Line* l) = 0;
    virtual void visitCircle(Circle* c) = 0;
    virtual void visitTriangleAdapter(TriangleAdapter* t) = 0;
    virtual void visitComposite(Composite* comp) = 0;
    virtual void visitFilledDecorator(FilledDecorator* d) = 0;
};

class XMLExportVisitor : public GraphVisitor {
    std::ostringstream out;
    int level = 0;
    void indent() { for(int i = 0; i < level; i++) out << "  "; }
public:
    void startDocument() {
        out << "<Scene>\n";
        level = 1;
    }

    void endDocument() {
        level = 0;
        indent();
        out << "</Scene>\n";
    }

    void visitPoint(Point* p) override {
        indent();
        out << "<Point x=\"" << p->getX() << "\" y=\"" << p->getY()
            << "\" color=\"" << (p->getColor() ? "true" : "false") << "\"/>\n";
    }
    void visitLine(Line* l) override {
        indent();
        out << "<Line x1=\"" << l->getX1() << "\" y1=\"" << l->getY1()
            << "\" x2=\"" << l->getX2() << "\" y2=\"" << l->getY2()
            << "\" color=\"" << (l->getColor() ? "true" : "false") << "\"/>\n";
    }
    void visitCircle(Circle* c) override {
        indent();
        out << "<Circle cx=\"" << c->getCx() << "\" cy=\"" << c->getCy()
            << "\" r=\"" << c->getR()
            << "\" color=\"" << (c->getColor() ? "true" : "false") << "\"/>\n";
    }
    void visitTriangleAdapter(TriangleAdapter* t) override {
        indent();
        out << "<Triangle x1=\"" << t->getX1() << "\" y1=\"" << t->getY1()
            << "\" x2=\"" << t->getX2() << "\" y2=\"" << t->getY2()
            << "\" x3=\"" << t->getX3() << "\" y3=\"" << t->getY3()
            << "\" color=\"" << (t->getColor() ? "true" : "false") << "\"/>\n";
    }
    void visitComposite(Composite* comp) override {
        indent(); out << "<Composite>\n";
        level++;
        for (auto* child : comp->getChildren()) child->accept(*this);
        level--;
        indent(); out << "</Composite>\n";
    }
    void visitFilledDecorator(FilledDecorator* d) override {
        indent(); out << "<FilledDecorator>\n";
        level++;
        d->getComponent()->accept(*this);
        level--;
        indent(); out << "</FilledDecorator>\n";
    }

    std::string getResult() const { return out.str(); }
};

// Making accept
void Point::accept(GraphVisitor& v)           { v.visitPoint(this); }
void Line::accept(GraphVisitor& v)            { v.visitLine(this); }
void Circle::accept(GraphVisitor& v)          { v.visitCircle(this); }
void TriangleAdapter::accept(GraphVisitor& v) { v.visitTriangleAdapter(this); }
void Composite::accept(GraphVisitor& v)       { v.visitComposite(this); }
void FilledDecorator::accept(GraphVisitor& v) { v.visitFilledDecorator(this); }

// ====================== 9. Making Chain of Responsibility + Observer ======================
struct MouseEvent { int x, y; std::string button; };

class EventObserver {
public:
    virtual ~EventObserver() = default;
    virtual void onMouseClick(const MouseEvent& e) = 0;
};

class WindowHandler {
protected:
    WindowHandler* next = nullptr;
    std::vector<EventObserver*> observers;
public:
    virtual ~WindowHandler() = default;
    void setNext(WindowHandler* n) { next = n; }
    void addObserver(EventObserver* obs) { observers.push_back(obs); }

    virtual bool handle(const MouseEvent& e) {
        for (auto* obs : observers) obs->onMouseClick(e);
        return next ? next->handle(e) : false;
    }
};

class ButtonHandler : public WindowHandler {
    std::string name;
public:
    ButtonHandler(std::string n) : name(std::move(n)) {}
    bool handle(const MouseEvent& e) override {
        if (e.x >= 10 && e.x <= 100 && e.y >= 10 && e.y <= 50) {
            std::cout << "[Chain] Button '" << name << "' handled click at (" << e.x << "," << e.y << ")\n";
            for (auto* obs : observers) obs->onMouseClick(e);
            return true;
        }
        return WindowHandler::handle(e);
    }
};

// ====================== main ======================
int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);

    ColorGraphFactory colorFactory;
    GraphicsFacade facade(&colorFactory);

    // Facade
    std::string command = "P 10,20; C 50,50,25; T 0,0,100,0,50,80; F";
    std::cout << "Facade query-string: " << command << "\n\n";
    facade.buildSceneFromString(command);
    Scene::getInstance()->drawAll();

    // Visitor
    std::cout << "=== Visitor (XML export) ===\n";
    XMLExportVisitor xmlVisitor;
    xmlVisitor.startDocument();
    Scene::getInstance()->accept(xmlVisitor);
    xmlVisitor.endDocument();
    std::cout << xmlVisitor.getResult() << std::endl;

    // Chain of Responsibility + Observer
    std::cout << "\n=== Chain of Responsibility + Observer ===\n";
    ButtonHandler* okBtn = new ButtonHandler("OK");
    ButtonHandler* cancelBtn = new ButtonHandler("Cancel");
    okBtn->setNext(cancelBtn);

    class ConsoleLogger : public EventObserver {
    public:
        void onMouseClick(const MouseEvent& e) override {
            std::cout << "[Observer] Event activate: click (" << e.x << "," << e.y << ")\n";
        }
    } logger;
    okBtn->addObserver(&logger);

    MouseEvent click{25, 30, "left"};
    okBtn->handle(click);

    delete cancelBtn;
    delete okBtn;

    return a.exec();
}
