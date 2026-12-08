#include <iostream>
#include <iomanip> 
using namespace std;


int process[1000];
int burst_time[1000];
int gantt_chart[1000];
int n;

void find_ganttChart() {
    gantt_chart[0] = 0; 
    
    
    for (int i = 1; i <= n; i++) {
        gantt_chart[i] = gantt_chart[i - 1] + burst_time[i];
    }

    cout << "Gantt chart : ";
    for (int i = 1; i <= n; i++) {
        cout << "P" << process[i];
        if (i < n) cout << "_>";
    }
    cout << endl;
}

void find_avgWaiting_time() {
    float awt = 0.0;
    int sum = 0;

    
    for (int i = 0; i < n; i++) {
        sum += gantt_chart[i];
    }

    awt = (float)sum / n;
    cout << "Average waiting time = " << fixed << setprecision(2) << awt << endl;
}

void find_avgTurnAround_time() {
    float att = 0.0;
    int sum = 0;

    
    for (int i = 1; i <= n; i++) {
        sum += gantt_chart[i];
    }

    att = (float)sum / n;
    cout << "Average turn around time = " << fixed << setprecision(2) << att << endl;
}

int main() {
    cout << "Enter number of process = ";
    cin >> n;

    cout << "Process _ Burst time:\n";
    for (int i = 1; i <= n; i++) {
        cin >> process[i] >> burst_time[i];
    }

    for (int i = 1; i < n; i++) {
        int position = i;
        for (int j = i + 1; j <= n; j++) {
            if (burst_time[j] < burst_time[position]) {
                position = j;
            }
        }

   
        int temp_bt = burst_time[i];
        burst_time[i] = burst_time[position];
        burst_time[position] = temp_bt;

        int temp_proc = process[i];
        process[i] = process[position];
        process[position] = temp_proc;
    }

    find_ganttChart();
    find_avgWaiting_time();
    find_avgTurnAround_time();

    return 0;
}