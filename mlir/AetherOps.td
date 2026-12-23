// mlir/AetherOps.td (v0.3.0.1)
#ifndef AETHER_OPS
#define AETHER_OPS
include "AetherDialect.td"
include "mlir/Interfaces/SideEffectInterfaces.td"
class Aether_Op<string mnemonic, list<Trait> traits = []> : Op<Aether_Dialect, mnemonic, traits>;
def Aether_CodecOp : Aether_Op<"codec", [Symbol]> {
  let arguments = (ins SymbolNameAttr:$sym_name, I64Attr:$block_size, StrAttr:$elem, F32Attr:$bpw);
  let assemblyFormat = "$sym_name attr-dict";
}
def Aether_AssertModOp : Aether_Op<"shape.assert_mod"> {
  let arguments = (ins StrAttr:$dim_name, I64Attr:$divisor, I64Attr:$expected, OptionalAttr<StrAttr>:$rhs_dim);
  let assemblyFormat = "$dim_name `,` $divisor `:` `i64` attr-dict";
}
def Aether_BitLinearOp : Aether_Op<"bit_linear", [Pure]> {
  let arguments = (ins AnyRankedTensor:$x, AnyRankedTensor:$w, OptionalAttr<FlatSymbolRefAttr>:$codec);
  let results = (outs AnyRankedTensor:$result);
}
def Aether_GatedDeltaNetOp : Aether_Op<"gated_deltanet"> {
  let arguments = (ins AnyRankedTensor:$q, AnyRankedTensor:$k, AnyRankedTensor:$v, AnyRankedTensor:$state);
  let results = (outs AnyRankedTensor:$out, AnyRankedTensor:$new_state);
}
def Aether_MlaAbsorbedOp : Aether_Op<"mla_absorbed"> {
  let arguments = (ins AnyRankedTensor:$q, AnyRankedTensor:$c_kv, AnyRankedTensor:$w_uk, AnyRankedTensor:$w_uv);
  let results = (outs AnyRankedTensor:$out);
}
def Aether_DroplessMoeOp : Aether_Op<"dropless_moe"> {
  let arguments = (ins AnyRankedTensor:$x, I64Attr:$experts, I64Attr:$top_k);
  let results = (outs AnyRankedTensor:$out);
}
#endif
