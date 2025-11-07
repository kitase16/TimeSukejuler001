#include <iostream>
#include <ctime>
//#include <array>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdint>

struct record_t {
	std::time_t time = 0;//1st
	std::clock_t clock = 0;//2nd.
};

struct record {
	std::string tag = "Tag!";
	std::string task = "easy easy!!";
	record_t Set = {};
	record_t Trigger = {};
};

record_t make_record_t(std::time_t t, std::clock_t c) {
	return { t,c };
}

record make_record(std::string s, record_t A, record_t B) {
	return { s,"task as?",A,B};
}

typedef std::vector<record> RecVec;

bool Add(RecVec& v, record r) {
	v.push_back(r);
	return true;
}
bool Del(RecVec& v, std::string t) {
	auto it = std::find_if(v.begin(), v.end(), [&](auto& s) {return t == s.tag; });
	v.erase(it);
	return true;
}

bool Erases(RecVec& v, record* r[],int n) {
	for (int i=0;i<n;i++){
		Del(v, r[i]->tag);
	}
	return true;

}
bool Set(RecVec& v, auto lf, auto Setter,const record& r) {
	for (auto& o : v) {
		if (lf(o)) { Setter(v,o,r); }
	}
	return true;
}

record& Get(RecVec& v, auto lf) {
	for (auto& o : v) {
		if (lf(o))return o;
	}

	return { "BAD_DATA_TAG.",{},{} };
}
auto Gets(RecVec& v ,auto lf) {
	std::vector<auto> R;

	for (auto& o : v) {
		if (lf(o)){R.push_back(&o); }
	}

	return R;
}

bool IsEllipse(const record& r) {

	if (r.Trigger.time < std::time(NULL)) {return false;}
	//i not see per clock.

	return true;
}


int main() {
	auto a = make_record("StartI", make_record_t(std::time(NULL), CLOCKS_PER_SEC), make_record_t(std::time(NULL) + 3, CLOCKS_PER_SEC));

	while (IsEllipse(a)) {
		std::cout << std::time(NULL)<<':'<<a.task << "\r";
	}

	std::cout << std::endl << "Done!" << std::endl;


	return 0;
}

