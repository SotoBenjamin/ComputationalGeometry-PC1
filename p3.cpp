#include<bits/stdc++.h>

using namespace std;

typedef long double ldb;
typedef long long ll;

#define all(v) (v).begin(), (v).end()
#define ff(i,a,b) for(int i = a;i<b;i++)
#define sz(x) (int) x.size()

template<typename T>
struct Pt{
	T x,y;
	
	Pt(): x(0),y(0){}
	Pt(T _x, T _y): x(_x), y(_y){}

	T norm(){return sqrt(x*x + y*y);}
	double angle(){
		return atan2(y,x);
	}
	
};


template<class T>
struct PtHash {
    size_t operator()(const Pt<T>& p) const noexcept {
        size_t h1 = std::hash<T>{}(p.x);
        size_t h2 = std::hash<T>{}(p.y);
        return h1 ^ (h2 + 0x9e3779b97f4a7c15ULL + (h1<<6) + (h1>>2));
    }
};


template<typename T>
T operator ^ (Pt<T> p1, Pt<T> p2){
	return p1.x * p2.y - p1.y * p2.x;
}

template<typename T>
T operator * (Pt<T> p1, Pt<T> p2){
	return p1.x * p2.x + p1.y * p2.y;
}

template<typename T> 
istream& operator >> (istream &is, Pt<T>& pt){
	return is >> pt.x >> pt.y;
}

template<typename T> 
ostream& operator << (ostream &os, const Pt<T>& pt){
	return os << pt.x <<" "<< pt.y;
}

template<typename T>
Pt<T> operator - (Pt<T> p1, Pt<T> p2){
	return Pt(p1.x - p2.x, p1.y - p2.y);
}

template<typename T>
Pt<T> operator + (Pt<T> p1, Pt<T> p2){
	return Pt(p1.x + p2.x, p1.y + p2.y);
}

template<typename T>
double angle (Pt<T>& p1, Pt<T>& p2){
	return abs(atan2((p1 ^ p2),(p1 * p2)));
}

template<typename T>
bool operator == (Pt<T> p1, Pt<T> p2){
	return (p1.x == p2.x && p1.y == p2.y);
}

template<typename T>
bool operator != (Pt<T> p1, Pt<T> p2){
	return (p1.x != p2.x || p1.y != p2.y);
}

template<typename T>
bool operator < (Pt<T> p1, Pt<T> p2){
	if(p1.x == p2.x) return p1.y < p2.y;
	return p1.x < p2.x;
}

template<typename T>
Pt<T> operator * (Pt<T> p1, T p2){
	return Pt(p1.x * p2, p1.y * p2);
}

template<typename T>
Pt<T> operator / (Pt<T> p1, T p2){
	return Pt(p1.x / p2, p1.y / p2);
}

template<typename T>
T ccw(Pt<T> o, Pt<T> v, Pt<T> p){
	return ((v - o) ^ (p - o));
}

template <typename T>
struct Segment{
	Pt<T> p1;
	Pt<T> p2;
};



vector<Pt<double>> convex_polygon(vector<Segment<double>> &segments){
	int n = sz(segments);
	unordered_map< Pt<double> , vector<Pt<double>> , PtHash<double> > adj;
	Pt<double> start = segments[0].p1;
	for(auto& s : segments){
		adj[s.p1].push_back(s.p2);
		adj[s.p2].push_back(s.p1);
		start = min(start,s.p1);
		start = min(start,s.p2);
	}
	vector<Pt<double>> ans = {start, adj[start][0]};
	auto prev = start;
	auto current = adj[start][0];
	while(sz(ans) < n){
		Pt<double> nxt;
		for(auto& p : adj[current]){
			if(p != prev){
				nxt = p;
				break;
			}
		}
		ans.push_back(nxt);
		prev = current;
		current = nxt;
	}
	if(ccw(ans[0],ans[1],ans[2]) < 0){
		return ans;
	}
	reverse(all(ans));
	return ans;
}

int main(){
	
	return 0;
}


