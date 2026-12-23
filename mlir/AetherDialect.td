// mlir/AetherDialect.td (v0.3.0.1)
#ifndef AETHER_DIALECT
#define AETHER_DIALECT
include "mlir/IR/OpBase.td"
include "mlir/IR/AttrTypeBase.td"
def Aether_Dialect : Dialect {
  let name = "aether";
  let summary = "KI-nativer Tensor-, Shape-, Codec- und Schedule-Dialekt fuer leichtgewichtige SLMs";
  let cppNamespace = "::mlir::aether";
  let useDefaultTypePrinterParser = 1;
}
def Aether_TensorType : TypeDef<Aether_Dialect, "Tensor"> {
  let mnemonic = "tensor";
  let parameters = (ins "Type":$elementType, ArrayRefParameter<"StringAttr">:$namedDims, ArrayRefParameter<"StringAttr">:$jaggedSyms);
  let assemblyFormat = "`<` $elementType `,` `[` $namedDims `]` (`,` `jagged` `=` `[` $jaggedSyms `]`)? `>`";
}
#endif
