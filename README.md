# Omni-Genome-Synthesizer 🧬💻

![Architecture](https://img.shields.io/badge/Architecture-Distributed%20Microservices-blue)
![C++ Core](https://img.shields.io/badge/Core-C%2B%2B20-orange)
![Python API](https://img.shields.io/badge/API-FastAPI-green)
![Frontend](https://img.shields.io/badge/Frontend-React%203D-cyan)

An **Enterprise-Grade Bioinformatics & Genomics Platform**. 

Omni-Genome-Synthesizer is a massive, multi-component distributed system designed to process, analyze, and visualize human whole-genome sequencing (WGS) data at unprecedented speeds. It combines extreme-performance C++ genome alignment with Python Deep Learning variant calling and WebGL 3D protein visualization.

## 🚀 System Architecture

```mermaid
graph TD
    Client[Web Browser - React 3D Frontend]
    API[Python FastAPI - Gateway & AI Controller]
    Core[C++ Core Engine - FM-Index Aligner]
    Model[PyTorch DeepVariant Model]
    
    Client -->|HTTP POST| API
    API -->|gRPC/FFI| Core
    API -->|Tensor Feed| Model
    
    Core -->|Alignment Data| API
    Model -->|Somatic Mutations| API
    API -->|JSON Response| Client
    
    subgraph Frontend [Frontend Tier]
        Client
    end
    
    subgraph Backend [Backend & Compute Tier]
        API
        Core
        Model
    end
```

## 📂 Project Structure

This is a massive monorepo containing multiple distinct micro-applications:

- `/core`: **C++20 High-Performance Engine.** Implements the Burrows-Wheeler Transform (BWT) and FM-Index algorithms. Capable of aligning 100,000 base pairs in microseconds. 
- `/api`: **Python FastAPI Backend.** Serves as the orchestration layer. It receives genome sequences, validates them using Pydantic, and routes them to Deep Learning models for cancer somatic mutation detection (Variant Calling).
- `/frontend`: **React & WebGPU Interface.** A sleek, dark-mode dashboard that displays mutation results and features an interactive 3D Protein Folding Viewer built with `react-three-fiber`.
- `/docs`: Architectural decision records and API swagger specs.
- `/scripts`: Deployment and CI/CD shell scripts.

## 🛠️ Build & Installation

Because this is a multi-language distributed system, each component must be built separately.

### 1. Build C++ Core Aligner
```bash
cd core
mkdir build && cd build
cmake ..
make -j8
./omni_aligner
```

### 2. Start Python AI API
```bash
cd api
pip install -r requirements.txt
uvicorn main:app --reload --port 8000
```

### 3. Launch React 3D Frontend
```bash
cd frontend
npm install
npm run dev
```

## 👨‍💻 Author
**Abdulkadir Turan** - Staff Engineer | Computational Genomics & Distributed Systems

## 📜 License
MIT License.
