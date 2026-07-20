import React, { useState } from 'react';

const VariantDashboard: React.FC = () => {
  const [loading, setLoading] = useState(false);
  const [results, setResults] = useState<any>(null);

  const handleAnalyze = async () => {
    setLoading(true);
    try {
      // Simulate API call to the Python FastAPI backend
      const response = await fetch('http://localhost:8000/api/v1/genomics/detect-variants', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({
          patient_id: "PT-9941",
          tumor_sample: { sequence: "ATCGTACG...TCGA...GCTAGCTA", reference_id: "GRCh38" },
          normal_sample: { sequence: "ATCGTACG...TTGA...GCTAGCTA", reference_id: "GRCh38" }
        })
      });
      const data = await response.json();
      setResults(data);
    } catch (err) {
      console.error(err);
    } finally {
      setLoading(false);
    }
  };

  return (
    <div className="dashboard">
      <h2>Deep Learning Somatic Variant Caller</h2>
      <p>Analyze whole-genome sequencing (WGS) data to detect cancer-causing mutations.</p>
      
      <button className="analyze-btn" onClick={handleAnalyze} disabled={loading}>
        {loading ? "Running Transformer Model..." : "Run Analysis"}
      </button>

      {results && (
        <div className="results-panel">
          <h3>Analysis Complete</h3>
          <p>Total Variants Found: {results.total_variants_found}</p>
          <p>Processing Time: {results.analysis_time_ms.toFixed(2)} ms</p>
          
          <table className="variants-table">
            <thead>
              <tr>
                <th>Chromosome</th>
                <th>Position</th>
                <th>Mutation</th>
                <th>Significance</th>
                <th>Confidence</th>
              </tr>
            </thead>
            <tbody>
              {results.variants.map((v: any, idx: number) => (
                <tr key={idx} className={v.clinical_significance.includes('Pathogenic') ? 'danger' : 'safe'}>
                  <td>{v.chromosome}</td>
                  <td>{v.position}</td>
                  <td>{v.reference_allele} → {v.alternate_allele}</td>
                  <td>{v.clinical_significance}</td>
                  <td>{(v.confidence_score * 100).toFixed(1)}%</td>
                </tr>
              ))}
            </tbody>
          </table>
        </div>
      )}
    </div>
  );
};

export default VariantDashboard;
