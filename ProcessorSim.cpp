#include "ProcessorSim.h"

ProcessorSim::ProcessorSim() {
    rng = gcnew Random();
    deviceRemaining = gcnew List<int>();
    taskQueue = new ::Queue<Task>(10000);

    isRunning = isPaused = adjustingDevices = false;
    nextTaskId = tickCount = totalCreated = totalCompleted = 0;

    BuildUI();
    InitSimulation();
}

ProcessorSim::~ProcessorSim() {
    if (timer != nullptr) timer->Stop();
    delete taskQueue;
    taskQueue = nullptr;
}

// ============================================================
//  Интерфейс
// ============================================================
void ProcessorSim::BuildUI() {
    this->Text = "Processor Simulator";
    this->Size = System::Drawing::Size(1000, 650);
    this->MinimumSize = System::Drawing::Size(800, 500);
    this->StartPosition = FormStartPosition::CenterScreen;

    Label^ lblD = gcnew Label();
    lblD->Text = "Устройства:";
    lblD->Location = System::Drawing::Point(10, 15);
    lblD->Size = System::Drawing::Size(55, 20);
    this->Controls->Add(lblD);

    nudDevices = gcnew NumericUpDown();
    nudDevices->Location = System::Drawing::Point(70, 13);
    nudDevices->Size = System::Drawing::Size(55, 20);
    nudDevices->Minimum = 1;
    nudDevices->Maximum = 64;
    nudDevices->Value = 4;
    this->Controls->Add(nudDevices);
    nudDevices->ValueChanged += gcnew EventHandler(this, &ProcessorSim::nudDevices_ValueChanged);

    Label^ lblP = gcnew Label();
    lblP->Text = "Вероятность:";
    lblP->Location = System::Drawing::Point(140, 15);
    lblP->Size = System::Drawing::Size(80, 20);
    this->Controls->Add(lblP);

    nudProbability = gcnew NumericUpDown();
    nudProbability->Location = System::Drawing::Point(225, 13);
    nudProbability->Size = System::Drawing::Size(60, 20);
    nudProbability->DecimalPlaces = 2;
    nudProbability->Increment = System::Decimal(0.05);
    nudProbability->Minimum = System::Decimal(0.0);
    nudProbability->Maximum = System::Decimal(1.0);
    nudProbability->Value = System::Decimal(0.5);
    this->Controls->Add(nudProbability);

    Label^ lblC = gcnew Label();
    lblC->Text = "Сложность:";
    lblC->Location = System::Drawing::Point(300, 15);
    lblC->Size = System::Drawing::Size(95, 20);
    this->Controls->Add(lblC);

    nudMaxComplexity = gcnew NumericUpDown();
    nudMaxComplexity->Location = System::Drawing::Point(400, 13);
    nudMaxComplexity->Size = System::Drawing::Size(55, 20);
    nudMaxComplexity->Minimum = 1;
    nudMaxComplexity->Maximum = 100;
    nudMaxComplexity->Value = 5;
    this->Controls->Add(nudMaxComplexity);

    btnStart = gcnew Button();
    btnStart->Text = "Старт";
    btnStart->Location = System::Drawing::Point(475, 11);
    btnStart->Size = System::Drawing::Size(82, 25);
    btnStart->Click += gcnew EventHandler(this, &ProcessorSim::btnStart_Click);
    this->Controls->Add(btnStart);

    btnPause = gcnew Button();
    btnPause->Text = "Пауза";
    btnPause->Location = System::Drawing::Point(565, 11);
    btnPause->Size = System::Drawing::Size(82, 25);
    btnPause->Enabled = false;
    btnPause->Click += gcnew EventHandler(this, &ProcessorSim::btnPause_Click);
    this->Controls->Add(btnPause);

    lblQueueTitle = gcnew Label();
    lblQueueTitle->Text = "Очередь задач";
    lblQueueTitle->Location = System::Drawing::Point(10, 50);
    lblQueueTitle->Size = System::Drawing::Size(150, 20);
    lblQueueTitle->Font = gcnew Drawing::Font(lblQueueTitle->Font, FontStyle::Bold);
    this->Controls->Add(lblQueueTitle);

    lstQueue = gcnew ListBox();
    lstQueue->Location = System::Drawing::Point(10, 75);
    lstQueue->Size = System::Drawing::Size(180, 400);
    lstQueue->Anchor = AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left;
    lstQueue->Font = gcnew Drawing::Font("Consolas", 10);
    this->Controls->Add(lstQueue);

    lblDevicesTitle = gcnew Label();
    lblDevicesTitle->Text = "Исполнительные устройства";
    lblDevicesTitle->Location = System::Drawing::Point(200, 50);
    lblDevicesTitle->Size = System::Drawing::Size(200, 20);
    lblDevicesTitle->Font = gcnew Drawing::Font(lblDevicesTitle->Font, FontStyle::Bold);
    this->Controls->Add(lblDevicesTitle);

    pnlDevices = gcnew Panel();
    pnlDevices->Location = System::Drawing::Point(200, 75);
    pnlDevices->Size = System::Drawing::Size(780, 400);
    pnlDevices->Anchor = AnchorStyles::Top | AnchorStyles::Bottom
        | AnchorStyles::Left | AnchorStyles::Right;
    pnlDevices->BorderStyle = BorderStyle::FixedSingle;
    pnlDevices->AutoScroll = true;
    pnlDevices->BackColor = Color::WhiteSmoke;
    this->Controls->Add(pnlDevices);

    lblStats = gcnew Label();
    lblStats->Location = System::Drawing::Point(10, 485);
    lblStats->Size = System::Drawing::Size(970, 90);
    lblStats->Anchor = AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
    lblStats->Font = gcnew Drawing::Font("Consolas", 10);
    lblStats->BorderStyle = BorderStyle::FixedSingle;
    this->Controls->Add(lblStats);

    timer = gcnew Timer();
    timer->Interval = 500;
    timer->Tick += gcnew EventHandler(this, &ProcessorSim::timer_Tick);
}

// ============================================================
//  Инициализация
// ============================================================
void ProcessorSim::InitSimulation() {
    nextTaskId = tickCount = totalCreated = totalCompleted = 0;
    taskQueue->clear();
    deviceRemaining->Clear();

    int n = System::Convert::ToInt32(nudDevices->Value);
    for (int i = 0; i < n; i++) deviceRemaining->Add(0);

    UpdateAll();
}

// ============================================================
//  Один тик симуляции
// ============================================================
void ProcessorSim::DoTick() {
    tickCount++;

    double prob = System::Convert::ToDouble(nudProbability->Value);
    if (rng->NextDouble() < prob && !taskQueue->isFull()) {
        int maxC = System::Convert::ToInt32(nudMaxComplexity->Value);
        int complexity = rng->Next(1, maxC + 1);
        taskQueue->push(Task{ nextTaskId++, complexity });
        totalCreated++;
    }

    for (int i = 0; i < deviceRemaining->Count; i++) {
        if (deviceRemaining[i] > 0 && --deviceRemaining[i] == 0)
            totalCompleted++;
    }

    while (taskQueue->getSize() > 0) {
        int freeIdx = -1;
        for (int i = 0; i < deviceRemaining->Count; i++) {
            if (deviceRemaining[i] == 0) { freeIdx = i; break; }
        }

        if (freeIdx < 0) {
            Task t = taskQueue->pop();
            taskQueue->push(t);
            break;
        }

        Task t = taskQueue->pop();
        deviceRemaining[freeIdx] = t.complexity;
    }
}

// ============================================================
//  Обработчик таймера
// ============================================================
void ProcessorSim::timer_Tick(Object^ sender, EventArgs^ e) {
    DoTick();
    UpdateAll();
}

// ============================================================
//  Обновление отображения
// ============================================================
void ProcessorSim::UpdateAll() {
    UpdateQueueDisplay();
    UpdateDeviceGrid();
    UpdateStats();
}

void ProcessorSim::UpdateQueueDisplay() {
    lstQueue->BeginUpdate();
    lstQueue->Items->Clear();

    int sz = taskQueue->getSize();
    for (int i = 0; i < sz; i++) {
        Task t = taskQueue->front();
        taskQueue->pop();
        taskQueue->push(t);

        lstQueue->Items->Add(String::Format("{0} (сложность: {1})", t.id, t.complexity));
    }

    lstQueue->EndUpdate();
}

void ProcessorSim::UpdateDeviceGrid() {
    pnlDevices->SuspendLayout();
    pnlDevices->Controls->Clear();

    int n = deviceRemaining->Count;
    if (n == 0) { pnlDevices->ResumeLayout(); return; }

    const int btnW = 80, btnH = 60, pad = 5;

    int panelW = pnlDevices->ClientSize.Width;
    if (panelW < 100) panelW = 780;
    int cols = Math::Max(1, panelW / (btnW + pad));
    int usedCols = Math::Min(cols, n);

    for (int i = 0; i < n; i++) {
        int row = i / usedCols;
        int col = i % usedCols;

        Button^ btn = gcnew Button();
        btn->Size = System::Drawing::Size(btnW, btnH);
        btn->Location = System::Drawing::Point(pad + col * (btnW + pad),
            pad + row * (btnH + pad));
        btn->FlatStyle = FlatStyle::Flat;
        btn->Font = gcnew Drawing::Font("Consolas", 10, FontStyle::Bold);
        btn->Enabled = false;

        int rem = deviceRemaining[i];
        if (rem > 0) {
            btn->Text = String::Format("D{0}\n{1}", i + 1, rem);
            btn->BackColor = Color::LightSalmon;
            btn->ForeColor = Color::DarkRed;
        }
        else {
            btn->Text = String::Format("D{0}\nfree", i + 1);
            btn->BackColor = Color::LightGreen;
            btn->ForeColor = Color::DarkGreen;
        }

        pnlDevices->Controls->Add(btn);
    }

    pnlDevices->ResumeLayout();
}

void ProcessorSim::UpdateStats() {
    int busy = 0;
    for (int i = 0; i < deviceRemaining->Count; i++)
        if (deviceRemaining[i] > 0) busy++;
    int freeD = deviceRemaining->Count - busy;

    String^ status;
    if (!isRunning)     status = "ОСТАНОВЛЕН  (нажмите Старт)";
    else if (isPaused)  status = "ПАУЗА";
    else                status = "ЗАПУЩЕН";

    lblStats->Text = String::Format(
        "Тик: {0}    Устройства: {1} (заняты={2}, свободны={3})    Очередь: {4}\r\n"
        "Создано: {5}    Завершено: {6}    В процессе: {7}\r\n"
        "Статус: {8}",
        tickCount,
        deviceRemaining->Count, busy, freeD,
        taskQueue->getSize(),
        totalCreated, totalCompleted, busy,
        status);
}

// ============================================================
//  Управление настройками
// ============================================================
void ProcessorSim::SetControlsEnabled(bool enabled) {
    nudDevices->Enabled = enabled;
    nudProbability->Enabled = enabled;
    nudMaxComplexity->Enabled = enabled;
}

void ProcessorSim::ApplyDeviceCountChange() {
    if (adjustingDevices) return;
    adjustingDevices = true;

    int newCount = System::Convert::ToInt32(nudDevices->Value);

    if (newCount > deviceRemaining->Count) {
        while (deviceRemaining->Count < newCount)
            deviceRemaining->Add(0);
    }
    else if (newCount < deviceRemaining->Count) {
        while (deviceRemaining->Count > newCount) {
            int last = deviceRemaining->Count - 1;
            if (deviceRemaining[last] == 0)
                deviceRemaining->RemoveAt(last);
            else
                break;
        }
    }

    if (System::Convert::ToInt32(nudDevices->Value) != deviceRemaining->Count)
        nudDevices->Value = System::Decimal(deviceRemaining->Count);

    adjustingDevices = false;
    UpdateDeviceGrid();
    UpdateStats();
}

void ProcessorSim::nudDevices_ValueChanged(Object^ sender, EventArgs^ e) {
    if (adjustingDevices) return;
    if (isRunning && !isPaused) return;
    ApplyDeviceCountChange();
}

// ============================================================
//  Кнопки
// ============================================================
void ProcessorSim::btnStart_Click(Object^ sender, EventArgs^ e) {
    if (!isRunning) {
        InitSimulation();
        isRunning = true;
        isPaused = false;
        timer->Start();

        btnStart->Text = "Стоп";
        btnPause->Enabled = true;
        btnPause->Text = "Пауза";
        SetControlsEnabled(false);
    }
    else {
        timer->Stop();
        isRunning = false;
        isPaused = false;

        btnStart->Text = "Старт";
        btnPause->Enabled = false;
        btnPause->Text = "Пауза";
        SetControlsEnabled(true);
        UpdateStats();
    }
}

void ProcessorSim::btnPause_Click(Object^ sender, EventArgs^ e) {
    if (!isRunning) return;

    if (!isPaused) {
        timer->Stop();
        isPaused = true;
        btnPause->Text = "Возобновить";
        SetControlsEnabled(true);
        UpdateStats();
    }
    else {
        ApplyDeviceCountChange();
        timer->Start();
        isPaused = false;
        btnPause->Text = "Пауза";
        SetControlsEnabled(false);
        UpdateStats();
    }
}