#pragma once
#include <string>
#include <stdexcept>
#include "constants.h"

enum CategorizesAs
{
	REPUBLICAN,
	DEMOCRAT
};

class Voter
{
public:
	static CategorizesAs getCategoryEnumeratorFromName(const std::string& categoryName);

	Voter(const std::string& categoryName, const char answers[FEATURES_COUNT]);

	bool isRepublican() const;
	bool hasMissingValue() const;
	char getFeatureAtIndex(size_t index) const;
	bool isClassifiedCorrectly(CategorizesAs predictedCategorization) const;
private:
	char answers[FEATURES_COUNT];
	CategorizesAs category;
};