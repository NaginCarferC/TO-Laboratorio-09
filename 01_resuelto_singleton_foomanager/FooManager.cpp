#include "FooManager.h"

std::unique_ptr<FooManager> FooManager::m_Inst = nullptr;

FooManager::FooManager() : SampleData(100) {}

FooManager::~FooManager() = default;
