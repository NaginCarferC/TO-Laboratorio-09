#ifndef FOOMANAGER_H
#define FOOMANAGER_H

#include <memory>

class FooManager {
public:
    int GetSampleData() const {
        return SampleData;
    }

    static void Create() {
        if (!m_Inst) {
            m_Inst.reset(new FooManager());
        }
    }

    static FooManager* GetInst() {
        return m_Inst.get();
    }

    FooManager(const FooManager&) = delete;
    FooManager& operator=(const FooManager&) = delete;

private:
    friend struct std::default_delete<FooManager>;

    FooManager();
    ~FooManager();

    int SampleData;
    static std::unique_ptr<FooManager> m_Inst;
};

#endif
