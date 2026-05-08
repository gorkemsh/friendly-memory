# AOG-Automation-System - State Memory (Version 2.0 - Refactoring)
* Tech Stack: C11, CMake, cJSON, Mongoose, Memory Pool/Arena, HTML/JS/CSS.
* Active Agents: 
  - Agent 1: Core & Memory Engine - [TODO] Pool Allocation (fragmentasyon önleme), Esnek Kabuk (dinamik string), Güvenli bellek yönetimi, Karakter standardizasyonu.
  - Agent 2: Advanced Structures - [COMPLETED] AVL Tree (Kategori), Max-Heap (AOG Öncelik), Graph (Uyumluluk), Multi-Hash Analizi entegre edildi.
  - Agent 3: API & Analytical Logic - [TODO] Detaylı veri çekme (Extensive Info), Benchmark API (Hash kıyaslama), Collision Analizi, Stok CRUD.
  - Agent 4: UI/UX Visualization - [TODO] Detaylı parça görünümü, Graph/Tree görselleştirme, Benchmark Dashboard.
  - Agent 5: Researcher & Documentation - [TODO] Akademik Rapor (ProjeRaporu.md), Matematiksel Modeller, Valgrind Analizi, Mühendislik Kararları Dokümantasyonu.
* Grading Rubric (Targeting 100): Problem Definition (10), Data Structure Selection (20), Working Software (20), Performance Analysis (20), Report Quality (15), Code Quality (10), Innovation (5).
* Rule: Strict boundaries between agents. Console outputs in Turkish without Turkish-specific chars (g,u,s,i,c,o).
* Data: 1.6 milyon satır (~72 MB JSON). Hedef: 1GB+ ölçeklenebilirlik.
* Veri Modeli: FastenerPart { *part_number (Dynamic), price, *category (Tree Link), *compat_list (Graph Link), *specs (Flexible Shell) }
* Hedef Karşılaştırma: O(1) vs O(log N) vs O(N) ve Hash Collision Analizi.
* Bellek Stratejisi: Pool Allocation / Arena Management. Sıfır fragmantasyon.