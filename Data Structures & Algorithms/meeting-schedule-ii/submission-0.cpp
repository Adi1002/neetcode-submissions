/**
 * Definition of Interval:
 * class Interval {
 * public:
 *     int start, end;
 *     Interval(int start, int end) {
 *         this->start = start;
 *         this->end = end;
 *     }
 * }
 */

class Solution {
public:
    int minMeetingRooms(vector<Interval>& intervals) {
        sort(intervals.begin(), intervals.end(), [](const Interval& a,
        const Interval& b){return a.start < b.start;});
        int count = 0;
        priority_queue<int, vector<int>, greater<int>> minHeap;
        for(int i=0; i<intervals.size(); i++){
            if(minHeap.empty()){
                minHeap.push(intervals[i].end);
                count++;
            }
            else if(intervals[i].start >= minHeap.top()){
                minHeap.pop();
                minHeap.push(intervals[i].end);
            }
            else{
                count++;
                minHeap.push(intervals[i].end);
            }
        }
        return count;
    }
};
