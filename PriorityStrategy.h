#pragma once
#include <algorithm>
#include <memory>

struct PriorityParams {
    double importance;
    double urgency;
    double waitSec;
};

class IPriorityStrategy {
public:
    virtual ~IPriorityStrategy() = default;
    virtual double compute(const PriorityParams& p) const = 0;
};

class MaxPriorityStrategy : public IPriorityStrategy {
public:
    double compute(const PriorityParams& p) const override;
};

class WeightedPriorityStrategy : public IPriorityStrategy {
public:
    double compute(const PriorityParams& p) const override;
};

class NormalizedWeightedPriorityStrategy : public IPriorityStrategy {
public:
    double compute(const PriorityParams& p) const override;
};

class PriorityCalculator {
public:
    explicit PriorityCalculator(std::unique_ptr<IPriorityStrategy> strategy);
    void setStrategy(std::unique_ptr<IPriorityStrategy> strategy);
    double calculate(const PriorityParams& p) const;

private:
    std::unique_ptr<IPriorityStrategy> strategy_;
};