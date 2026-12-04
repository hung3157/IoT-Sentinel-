#include "risk_engine.h"

RiskAssessment RiskEngine::evaluate(const Device& device,
                                    unsigned long now) const {
    unsigned int score = 0;
    if (!device.known) {
        score += SentinelConfig::kRiskUnknownWeight;
    }
    if (device.filteredRSSI >= SentinelConfig::kStrongRssiThresholdDbm) {
        score += SentinelConfig::kRiskStrongRssiWeight;
    }
    if (device.seenCount >= SentinelConfig::kRiskPersistenceSeenCount ||
        (now >= device.firstSeen &&
         now - device.firstSeen >= SentinelConfig::kRiskPersistenceMs)) {
        score += SentinelConfig::kRiskPersistentWeight;
    }
    if (device.rssiTrend == RSSI_APPROACHING) {
        score += SentinelConfig::kRiskApproachingWeight;
    }
    if (device.packetsPerMinute >=
        SentinelConfig::kHighActivityPacketsPerMinute) {
        score += SentinelConfig::kRiskHighActivityWeight;
    }

    if (score > SentinelConfig::kRiskMaxScore) {
        score = SentinelConfig::kRiskMaxScore;
    }

    RiskAssessment assessment{};
    assessment.score = (uint8_t)score;
    if (score <= SentinelConfig::kRiskMediumMaxScore) {
        assessment.level = RISK_LOW;
    } else if (score <= SentinelConfig::kRiskHighMaxScore) {
        assessment.level = RISK_MEDIUM;
    } else {
        assessment.level = RISK_HIGH;
    }
    return assessment;
}
