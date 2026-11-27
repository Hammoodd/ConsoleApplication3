#include "PriorityStrategy.h"

double MaxPriorityStrategy::compute(const PriorityParams& p) const {
    return std::max({ p.importance, p.urgency, p.waitSec / 60.0 });
}

double WeightedPriorityStrategy::compute(const PriorityParams& p) const {
    return 0.5 * p.importance + 0.35 * p.urgency + 0.15 * (p.waitSec / 60.0);
}

double NormalizedWeightedPriorityStrategy::compute(const PriorityParams& p) const {
    double normWait = std::min(10.0, p.waitSec / 30.0);
    return (0.4 * (p.importance / 10.0) + 0.4 * (p.urgency / 10.0) + 0.2 * (normWait / 10.0)) * 100.0;
}

PriorityCalculator::PriorityCalculator(std::unique_ptr<IPriorityStrategy> strategy)
    : strategy_(std::move(strategy)) {
}

void PriorityCalculator::setStrategy(std::unique_ptr<IPriorityStrategy> strategy) {
    strategy_ = std::move(strategy);
}

double PriorityCalculator::calculate(const PriorityParams& p) const {
    return strategy_->compute(p);
}