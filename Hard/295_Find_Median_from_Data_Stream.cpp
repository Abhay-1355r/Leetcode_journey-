class MedianFinder {
public:
 vector<double>pq;
 MedianFinder() {
 pq.clear();
 }
 void addNum(int num) {
 auto it = lower_bound(pq.begin(), pq.end(), num);
 pq.insert(it,num);
 }
 double findMedian() {
 int size=pq.size();
 if(size%2==1) return pq [size/2];
 return (pq [size/2]+pq [size/2-1])/2;
 }
};

/**
 * Your MedianFinder object will be instantiated and called as such:
 * MedianFinder* obj = new MedianFinder();
 * obj->addNum(num);
 * double param_2 = obj->findMedian();
 */
