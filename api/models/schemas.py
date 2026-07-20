from pydantic import BaseModel, Field
from typing import List

class GenomeSequence(BaseModel):
    sequence: str = Field(..., description="The DNA sequence string containing A, C, G, T")
    reference_id: str = Field("GRCh38", description="Reference genome assembly ID")

class VariantDetectionRequest(BaseModel):
    patient_id: str
    tumor_sample: GenomeSequence
    normal_sample: GenomeSequence

class DetectedVariant(BaseModel):
    chromosome: str
    position: int
    reference_allele: str
    alternate_allele: str
    confidence_score: float
    mutation_type: str # e.g., "SNP", "INDEL"
    clinical_significance: str # e.g., "Pathogenic", "Benign"

class VariantDetectionResponse(BaseModel):
    patient_id: str
    variants: List[DetectedVariant]
    total_variants_found: int
    analysis_time_ms: float
