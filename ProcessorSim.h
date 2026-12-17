#pragma once

#include "include/queue.hpp"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;

struct Task {
    int id;
    int complexity;
};

public ref class ProcessorSim : public Form {
public:
    ProcessorSim();
    ~ProcessorSim();

private:
    NumericUpDown^ nudDevices;
    NumericUpDown^ nudProbability;
    NumericUpDown^ nudMaxComplexity;
    Button^ btnStart;
    Button^ btnPause;
    Timer^ timer;
    ListBox^ lstQueue;
    Panel^ pnlDevices;
    Label^ lblQueueTitle;
    Label^ lblDevicesTitle;
    Label^ lblStats;

    bool isRunning, isPaused, adjustingDevices;
    int  nextTaskId, tickCount, totalCreated, totalCompleted;

    ::Queue<Task>* taskQueue;
    List<int>^ deviceRemaining;

    Random^ rng;

    void BuildUI();
    void InitSimulation();
    void DoTick();
    void UpdateAll();
    void UpdateQueueDisplay();
    void UpdateDeviceGrid();
    void UpdateStats();
    void ApplyDeviceCountChange();
    void SetControlsEnabled(bool enabled);

    void btnStart_Click(Object^ sender, EventArgs^ e);
    void btnPause_Click(Object^ sender, EventArgs^ e);
    void timer_Tick(Object^ sender, EventArgs^ e);
    void nudDevices_ValueChanged(Object^ sender, EventArgs^ e);
};