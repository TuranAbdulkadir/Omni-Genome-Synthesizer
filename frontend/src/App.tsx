import React, { useState } from 'react';
import VariantDashboard from './components/VariantDashboard';
import ProteinViewer from './components/ProteinViewer';
import './index.css';

function App() {
  const [activeTab, setActiveTab] = useState<'variants' | 'protein'>('variants');

  return (
    <div className="app-container">
      <header className="header">
        <h1>Omni-Genome-Synthesizer</h1>
        <p className="subtitle">Enterprise Bioinformatics & Genomics Platform</p>
        <nav className="tabs">
          <button 
            className={activeTab === 'variants' ? 'active' : ''} 
            onClick={() => setActiveTab('variants')}
          >
            DeepVariant AI Analysis
          </button>
          <button 
            className={activeTab === 'protein' ? 'active' : ''} 
            onClick={() => setActiveTab('protein')}
          >
            3D Protein Fold Viewer (WebGPU)
          </button>
        </nav>
      </header>

      <main className="main-content">
        {activeTab === 'variants' ? <VariantDashboard /> : <ProteinViewer />}
      </main>
    </div>
  );
}

export default App;
