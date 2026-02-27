// RUN: mlir-opt %s --transform-interpreter='entry-point=innerreduction' | FileCheck %s --check-prefix=INNER_REDUCTION,ALL
// RUN: mlir-opt %s --transform-interpreter='entry-point=innerparallel' | FileCheck %s --check-prefix=INNER_PARALLEL,ALL

//=============================================================================
// Tests for the FlattenMultiReduction pattern
//=============================================================================

// ALL-LABEL:   func.func @reduction_inner(
// ALL-SAME:                 %[[VEC:.*]]: vector<2x3x4x5xi32>,
// ALL-SAME:                  %[[ACC:.*]]: vector<2x3xi32>) -> vector<2x3xi32> {

// INNER_REDUCTION:           %[[VEC_SC:.*]] = vector.shape_cast %[[VEC]] : vector<2x3x4x5xi32> to vector<6x20xi32>
// INNER_REDUCTION:           %[[ACC_SC:.*]] = vector.shape_cast %[[ACC]] : vector<2x3xi32> to vector<6xi32>
// INNER_REDUCTION:           %[[MULTI_REDUCTION_0:.*]] = vector.multi_reduction <add>, %[[VEC_SC]], %[[ACC_SC]] [1] : vector<6x20xi32> to vector<6xi32>
// INNER_REDUCTION:           %[[RES:.*]] = vector.shape_cast %[[MULTI_REDUCTION_0]] : vector<6xi32> to vector<2x3xi32>
// INNER_REDUCTION:           return %[[RES]]

// INNER_PARALLEL:           %[[RES:.*]] = vector.multi_reduction <add>, %[[VEC]], %[[ACC]] [2, 3] : vector<2x3x4x5xi32> to vector<2x3xi32>
// INNER_PARALLEL:           return %[[RES]]
func.func @reduction_inner(%vec: vector<2x3x4x5xi32>, %acc: vector<2x3xi32>) -> vector<2x3xi32> {
    %0 = vector.multi_reduction <add>, %vec, %acc [2, 3] : vector<2x3x4x5xi32> to vector<2x3xi32>
    return %0 : vector<2x3xi32>
}

// ALL-LABEL:   func.func @reduction_outer(
// ALL-SAME:                  %[[VEC:.*]]: vector<2x3x4x5xi32>,
// ALL-SAME:                  %[[ACC:.*]]: vector<4x5xi32>) -> vector<4x5xi32> {
// INNER_REDUCTION:           %[[RES:.*]] = vector.multi_reduction <add>, %[[VEC]], %[[ACC]] [0, 1] : vector<2x3x4x5xi32> to vector<4x5xi32>
// INNER_REDUCTION:           return %[[RES]] : vector<4x5xi32>

// INNER_PARALLEL:            %[[VEC_SC:.*]] = vector.shape_cast %[[VEC]] : vector<2x3x4x5xi32> to vector<6x20xi32>
// INNER_PARALLEL:            %[[ACC_SC:.*]] = vector.shape_cast %[[ACC]] : vector<4x5xi32> to vector<20xi32>
// INNER_PARALLEL:            %[[MULTI_REDUCTION_0:.*]] = vector.multi_reduction <add>, %[[VEC_SC]], %[[ACC_SC]] [0] : vector<6x20xi32> to vector<20xi32>
// INNER_PARALLEL:            %[[RES:.*]] = vector.shape_cast %[[MULTI_REDUCTION_0]] : vector<20xi32> to vector<4x5xi32>
// INNER_PARALLEL:            return %[[RES]] 
func.func @reduction_outer(%arg0: vector<2x3x4x5xi32>, %acc: vector<4x5xi32>) -> vector<4x5xi32> {
    %0 = vector.multi_reduction <add>, %arg0, %acc [0, 1] : vector<2x3x4x5xi32> to vector<4x5xi32>
    return %0 : vector<4x5xi32>
}

module attributes {transform.with_named_sequence} {
  transform.named_sequence @innerreduction(%root : !transform.any_op {transform.readonly}) {
    %func_op = transform.structured.match ops{["func.func"]} in %root : (!transform.any_op) -> !transform.op<"func.func">
    transform.apply_patterns to %func_op {
      transform.apply_patterns.vector.multi_reduction_flatten lowering_strategy = "innerreduction"
    } : !transform.op<"func.func">
    transform.yield
  }

  transform.named_sequence @innerparallel(%root : !transform.any_op {transform.readonly}) {
    %func_op = transform.structured.match ops{["func.func"]} in %root : (!transform.any_op) -> !transform.op<"func.func">
    transform.apply_patterns to %func_op {
      transform.apply_patterns.vector.multi_reduction_flatten lowering_strategy = "innerparallel"
    } : !transform.op<"func.func">
    transform.yield
  }
}
