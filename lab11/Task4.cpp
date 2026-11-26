/*
 * Lab 11 - Task 4
 * There are n workers. You are given two integer arrays quality and wage where
 * quality[i] is the quality of the ith worker and wage[i] is the minimum wage
 * expectation for the ith worker. We want to hire exactly k workers to form a
 * paid group where every worker is paid at least their minimum wage expectation
 * and pay is directly proportional to quality. Return the least amount of money
 * needed to form a paid group (within 10^-5).
 *
 * Example 1: Input: quality = [10,20,5], wage = [70,50,30], k = 2 -> Output: 105.00000
 * Example 2: Input: quality = [3,1,10,10,1], wage = [4,8,2,2,7], k = 3 -> Output: 30.66667
 */

#include <iostream>
#include<queue>
#include<iomanip>
#include<algorithm>
#include<vector>
using namespace std;
int main() {
   int n,k;
   cin>>n;
   vector<int> quality(n);
   vector<int> wages(n);
   for(int i=0;i<n;i++){
     cin>>quality[i];
   }
   for(int i=0;i<n;i++){
    cin>>wages[i];
   }
   cin>>k;

 vector<pair<double,int>> workers;

 for(int i=0;i<n;i++){
    double ratio = (double)wages[i]/quality[i];
    workers.push_back({ratio,quality[i]});
 }
    sort(workers.begin(), workers.end());
 priority_queue<int> pq;
 long long sum = 0;
 double ans = 1e18;

 for(int i=0;i<n;i++){
    double ratio = workers[i].first;
    int q = workers[i].second;

    pq.push(q);
    sum += q;


    if(pq.size()>k){
        sum = sum - pq.top();
        pq.pop();
    }
    if(pq.size()==k){
        double cost = ratio*sum;
        ans = min(ans,cost);
    }
    
 }
  cout << fixed << setprecision(5);
    cout << "Minimum Cost: " << ans;
    return 0;
}