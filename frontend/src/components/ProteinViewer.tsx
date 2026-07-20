import React from 'react';
import { Canvas } from '@react-three/fiber';
import { OrbitControls, Sphere, Line } from '@react-three/drei';

/**
 * Simulates a 3D Protein Folding Viewer (AlphaFold style)
 * In a real application, this parses PDB (Protein Data Bank) files
 * and renders molecular structures.
 */
const ProteinViewer: React.FC = () => {
  return (
    <div className="protein-viewer">
      <h2>AlphaFold 3D Molecular Viewer</h2>
      <p>Interactive rendering of predicted protein structures using WebGL/WebGPU.</p>
      
      <div className="canvas-container" style={{ height: '500px', background: '#0a0a0a', borderRadius: '12px' }}>
        <Canvas camera={{ position: [0, 0, 15] }}>
          <ambientLight intensity={0.5} />
          <pointLight position={[10, 10, 10]} intensity={1.5} />
          <OrbitControls autoRotate autoRotateSpeed={2.0} />
          
          {/* Simulated Alpha-Helix Structure */}
          {Array.from({ length: 20 }).map((_, i) => {
            const y = (i - 10) * 0.5;
            const x = Math.sin(i * 0.8) * 3;
            const z = Math.cos(i * 0.8) * 3;
            return (
              <group key={i}>
                <Sphere position={[x, y, z]} args={[0.3, 16, 16]}>
                  <meshStandardMaterial color={i % 2 === 0 ? "#4facfe" : "#00f2fe"} />
                </Sphere>
              </group>
            );
          })}

          {/* Connective Bonds */}
          <Line
            points={Array.from({ length: 20 }).map((_, i) => [
              Math.sin(i * 0.8) * 3,
              (i - 10) * 0.5,
              Math.cos(i * 0.8) * 3
            ])}
            color="white"
            lineWidth={2}
          />
        </Canvas>
      </div>
    </div>
  );
};

export default ProteinViewer;
