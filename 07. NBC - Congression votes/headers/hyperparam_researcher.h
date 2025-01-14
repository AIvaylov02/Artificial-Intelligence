#pragma once
#include "helper_functions.h"

struct LambdaStruct
{
	LambdaStruct(double lambda, double learnMean, double learnSD, double tenFoldMean, double tenFoldSD, double testMean, double testSD);

	double lambda;
	double learnMean, learnSD;
	double testMean, testSD;
	double tenFoldMean, tenFoldSD;

	friend bool operator<(const LambdaStruct& left, const LambdaStruct& right);
};

void investigateLambda(const std::vector<Voter*>& voters, std::mt19937& generator, bool skipUncertainValues);
