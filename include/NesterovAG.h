#pragma once

#include "AbstractOptimizer.h"

class NesterovAG : public AbstractOptimizer {
public:
private:
    virtual void initialize() override;
    virtual void step(double lr) override;
};
