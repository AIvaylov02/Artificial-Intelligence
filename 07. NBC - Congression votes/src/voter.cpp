#include "../headers/voter.h"

Voter::Voter(const std::string& categoryName, const char answers[FEATURES_COUNT])
{
	category = getCategoryEnumeratorFromName(categoryName);
	for (unsigned short i = 0; i < FEATURES_COUNT; i++)
	{
		this->answers[i] = answers[i];
	}
}

CategorizesAs Voter::getCategoryEnumeratorFromName(const std::string& categoryName)
{
	if (categoryName == "republican")
		return CategorizesAs::REPUBLICAN;
	else if (categoryName == "democrat")
		return CategorizesAs::DEMOCRAT;

	std::string exceptionMessage = "Invalid voter type has been received by the program. It is " +  categoryName;
	throw std::domain_error(exceptionMessage);
}

bool Voter::isRepublican() const
{
	return category == CategorizesAs::REPUBLICAN;
}

bool Voter::hasMissingValue() const
{
	for (size_t i = 0; i < FEATURES_COUNT; i++)
		if (answers[i] == MISSING_VALUE)
			return true;
	return false;
}

char Voter::getFeatureAtIndex(size_t index) const
{
	if (index >= FEATURES_COUNT)
	{
		std::string exceptionMessage = "Provided index " + std::to_string(index) +
			" is greater than the count of supported features " + std::to_string(FEATURES_COUNT) + "!";
		throw std::out_of_range(exceptionMessage);
	}
	return answers[index];
}

bool Voter::isClassifiedCorrectly(CategorizesAs predictedCategorization) const
{
	return category == predictedCategorization;
}
