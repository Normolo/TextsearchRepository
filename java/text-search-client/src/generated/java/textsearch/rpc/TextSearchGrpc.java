package textsearch.rpc;

import static io.grpc.MethodDescriptor.generateFullMethodName;

/**
 */
@io.grpc.stub.annotations.GrpcGenerated
public final class TextSearchGrpc {

  private TextSearchGrpc() {}

  public static final java.lang.String SERVICE_NAME = "textsearch.rpc.TextSearch";

  // Static method descriptors that strictly reflect the proto.
  private static volatile io.grpc.MethodDescriptor<textsearch.rpc.UploadDocumentRequest,
      textsearch.rpc.UploadDocumentResponse> getUploadDocumentMethod;

  @io.grpc.stub.annotations.RpcMethod(
      fullMethodName = SERVICE_NAME + '/' + "UploadDocument",
      requestType = textsearch.rpc.UploadDocumentRequest.class,
      responseType = textsearch.rpc.UploadDocumentResponse.class,
      methodType = io.grpc.MethodDescriptor.MethodType.UNARY)
  public static io.grpc.MethodDescriptor<textsearch.rpc.UploadDocumentRequest,
      textsearch.rpc.UploadDocumentResponse> getUploadDocumentMethod() {
    io.grpc.MethodDescriptor<textsearch.rpc.UploadDocumentRequest, textsearch.rpc.UploadDocumentResponse> getUploadDocumentMethod;
    if ((getUploadDocumentMethod = TextSearchGrpc.getUploadDocumentMethod) == null) {
      synchronized (TextSearchGrpc.class) {
        if ((getUploadDocumentMethod = TextSearchGrpc.getUploadDocumentMethod) == null) {
          TextSearchGrpc.getUploadDocumentMethod = getUploadDocumentMethod =
              io.grpc.MethodDescriptor.<textsearch.rpc.UploadDocumentRequest, textsearch.rpc.UploadDocumentResponse>newBuilder()
              .setType(io.grpc.MethodDescriptor.MethodType.UNARY)
              .setFullMethodName(generateFullMethodName(SERVICE_NAME, "UploadDocument"))
              .setSampledToLocalTracing(true)
              .setRequestMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.UploadDocumentRequest.getDefaultInstance()))
              .setResponseMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.UploadDocumentResponse.getDefaultInstance()))
              .setSchemaDescriptor(new TextSearchMethodDescriptorSupplier("UploadDocument"))
              .build();
        }
      }
    }
    return getUploadDocumentMethod;
  }

  private static volatile io.grpc.MethodDescriptor<textsearch.rpc.DeleteDocumentRequest,
      textsearch.rpc.DeleteDocumentResponse> getDeleteDocumentMethod;

  @io.grpc.stub.annotations.RpcMethod(
      fullMethodName = SERVICE_NAME + '/' + "DeleteDocument",
      requestType = textsearch.rpc.DeleteDocumentRequest.class,
      responseType = textsearch.rpc.DeleteDocumentResponse.class,
      methodType = io.grpc.MethodDescriptor.MethodType.UNARY)
  public static io.grpc.MethodDescriptor<textsearch.rpc.DeleteDocumentRequest,
      textsearch.rpc.DeleteDocumentResponse> getDeleteDocumentMethod() {
    io.grpc.MethodDescriptor<textsearch.rpc.DeleteDocumentRequest, textsearch.rpc.DeleteDocumentResponse> getDeleteDocumentMethod;
    if ((getDeleteDocumentMethod = TextSearchGrpc.getDeleteDocumentMethod) == null) {
      synchronized (TextSearchGrpc.class) {
        if ((getDeleteDocumentMethod = TextSearchGrpc.getDeleteDocumentMethod) == null) {
          TextSearchGrpc.getDeleteDocumentMethod = getDeleteDocumentMethod =
              io.grpc.MethodDescriptor.<textsearch.rpc.DeleteDocumentRequest, textsearch.rpc.DeleteDocumentResponse>newBuilder()
              .setType(io.grpc.MethodDescriptor.MethodType.UNARY)
              .setFullMethodName(generateFullMethodName(SERVICE_NAME, "DeleteDocument"))
              .setSampledToLocalTracing(true)
              .setRequestMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.DeleteDocumentRequest.getDefaultInstance()))
              .setResponseMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.DeleteDocumentResponse.getDefaultInstance()))
              .setSchemaDescriptor(new TextSearchMethodDescriptorSupplier("DeleteDocument"))
              .build();
        }
      }
    }
    return getDeleteDocumentMethod;
  }

  private static volatile io.grpc.MethodDescriptor<textsearch.rpc.SearchRequest,
      textsearch.rpc.SearchResponse> getSearchMethod;

  @io.grpc.stub.annotations.RpcMethod(
      fullMethodName = SERVICE_NAME + '/' + "Search",
      requestType = textsearch.rpc.SearchRequest.class,
      responseType = textsearch.rpc.SearchResponse.class,
      methodType = io.grpc.MethodDescriptor.MethodType.UNARY)
  public static io.grpc.MethodDescriptor<textsearch.rpc.SearchRequest,
      textsearch.rpc.SearchResponse> getSearchMethod() {
    io.grpc.MethodDescriptor<textsearch.rpc.SearchRequest, textsearch.rpc.SearchResponse> getSearchMethod;
    if ((getSearchMethod = TextSearchGrpc.getSearchMethod) == null) {
      synchronized (TextSearchGrpc.class) {
        if ((getSearchMethod = TextSearchGrpc.getSearchMethod) == null) {
          TextSearchGrpc.getSearchMethod = getSearchMethod =
              io.grpc.MethodDescriptor.<textsearch.rpc.SearchRequest, textsearch.rpc.SearchResponse>newBuilder()
              .setType(io.grpc.MethodDescriptor.MethodType.UNARY)
              .setFullMethodName(generateFullMethodName(SERVICE_NAME, "Search"))
              .setSampledToLocalTracing(true)
              .setRequestMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.SearchRequest.getDefaultInstance()))
              .setResponseMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.SearchResponse.getDefaultInstance()))
              .setSchemaDescriptor(new TextSearchMethodDescriptorSupplier("Search"))
              .build();
        }
      }
    }
    return getSearchMethod;
  }

  private static volatile io.grpc.MethodDescriptor<textsearch.rpc.GetDocumentRequest,
      textsearch.rpc.GetDocumentResponse> getGetDocumentMethod;

  @io.grpc.stub.annotations.RpcMethod(
      fullMethodName = SERVICE_NAME + '/' + "GetDocument",
      requestType = textsearch.rpc.GetDocumentRequest.class,
      responseType = textsearch.rpc.GetDocumentResponse.class,
      methodType = io.grpc.MethodDescriptor.MethodType.UNARY)
  public static io.grpc.MethodDescriptor<textsearch.rpc.GetDocumentRequest,
      textsearch.rpc.GetDocumentResponse> getGetDocumentMethod() {
    io.grpc.MethodDescriptor<textsearch.rpc.GetDocumentRequest, textsearch.rpc.GetDocumentResponse> getGetDocumentMethod;
    if ((getGetDocumentMethod = TextSearchGrpc.getGetDocumentMethod) == null) {
      synchronized (TextSearchGrpc.class) {
        if ((getGetDocumentMethod = TextSearchGrpc.getGetDocumentMethod) == null) {
          TextSearchGrpc.getGetDocumentMethod = getGetDocumentMethod =
              io.grpc.MethodDescriptor.<textsearch.rpc.GetDocumentRequest, textsearch.rpc.GetDocumentResponse>newBuilder()
              .setType(io.grpc.MethodDescriptor.MethodType.UNARY)
              .setFullMethodName(generateFullMethodName(SERVICE_NAME, "GetDocument"))
              .setSampledToLocalTracing(true)
              .setRequestMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.GetDocumentRequest.getDefaultInstance()))
              .setResponseMarshaller(io.grpc.protobuf.ProtoUtils.marshaller(
                  textsearch.rpc.GetDocumentResponse.getDefaultInstance()))
              .setSchemaDescriptor(new TextSearchMethodDescriptorSupplier("GetDocument"))
              .build();
        }
      }
    }
    return getGetDocumentMethod;
  }

  /**
   * Creates a new async stub that supports all call types for the service
   */
  public static TextSearchStub newStub(io.grpc.Channel channel) {
    io.grpc.stub.AbstractStub.StubFactory<TextSearchStub> factory =
      new io.grpc.stub.AbstractStub.StubFactory<TextSearchStub>() {
        @java.lang.Override
        public TextSearchStub newStub(io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
          return new TextSearchStub(channel, callOptions);
        }
      };
    return TextSearchStub.newStub(factory, channel);
  }

  /**
   * Creates a new blocking-style stub that supports all types of calls on the service
   */
  public static TextSearchBlockingV2Stub newBlockingV2Stub(
      io.grpc.Channel channel) {
    io.grpc.stub.AbstractStub.StubFactory<TextSearchBlockingV2Stub> factory =
      new io.grpc.stub.AbstractStub.StubFactory<TextSearchBlockingV2Stub>() {
        @java.lang.Override
        public TextSearchBlockingV2Stub newStub(io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
          return new TextSearchBlockingV2Stub(channel, callOptions);
        }
      };
    return TextSearchBlockingV2Stub.newStub(factory, channel);
  }

  /**
   * Creates a new blocking-style stub that supports unary and streaming output calls on the service
   */
  public static TextSearchBlockingStub newBlockingStub(
      io.grpc.Channel channel) {
    io.grpc.stub.AbstractStub.StubFactory<TextSearchBlockingStub> factory =
      new io.grpc.stub.AbstractStub.StubFactory<TextSearchBlockingStub>() {
        @java.lang.Override
        public TextSearchBlockingStub newStub(io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
          return new TextSearchBlockingStub(channel, callOptions);
        }
      };
    return TextSearchBlockingStub.newStub(factory, channel);
  }

  /**
   * Creates a new ListenableFuture-style stub that supports unary calls on the service
   */
  public static TextSearchFutureStub newFutureStub(
      io.grpc.Channel channel) {
    io.grpc.stub.AbstractStub.StubFactory<TextSearchFutureStub> factory =
      new io.grpc.stub.AbstractStub.StubFactory<TextSearchFutureStub>() {
        @java.lang.Override
        public TextSearchFutureStub newStub(io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
          return new TextSearchFutureStub(channel, callOptions);
        }
      };
    return TextSearchFutureStub.newStub(factory, channel);
  }

  /**
   */
  public interface AsyncService {

    /**
     * <pre>
     * Stores a document and indexes it; returns its new identifier.
     * </pre>
     */
    default void uploadDocument(textsearch.rpc.UploadDocumentRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.UploadDocumentResponse> responseObserver) {
      io.grpc.stub.ServerCalls.asyncUnimplementedUnaryCall(getUploadDocumentMethod(), responseObserver);
    }

    /**
     * <pre>
     * Marks a document as deleted; it disappears from searches and retrieval.
     * </pre>
     */
    default void deleteDocument(textsearch.rpc.DeleteDocumentRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.DeleteDocumentResponse> responseObserver) {
      io.grpc.stub.ServerCalls.asyncUnimplementedUnaryCall(getDeleteDocumentMethod(), responseObserver);
    }

    /**
     * <pre>
     * Ranked conjunctive (AND) keyword search.
     * </pre>
     */
    default void search(textsearch.rpc.SearchRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.SearchResponse> responseObserver) {
      io.grpc.stub.ServerCalls.asyncUnimplementedUnaryCall(getSearchMethod(), responseObserver);
    }

    /**
     * <pre>
     * Returns the full text of a document.
     * </pre>
     */
    default void getDocument(textsearch.rpc.GetDocumentRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.GetDocumentResponse> responseObserver) {
      io.grpc.stub.ServerCalls.asyncUnimplementedUnaryCall(getGetDocumentMethod(), responseObserver);
    }
  }

  /**
   * Base class for the server implementation of the service TextSearch.
   */
  public static abstract class TextSearchImplBase
      implements io.grpc.BindableService, AsyncService {

    @java.lang.Override public final io.grpc.ServerServiceDefinition bindService() {
      return TextSearchGrpc.bindService(this);
    }
  }

  /**
   * A stub to allow clients to do asynchronous rpc calls to service TextSearch.
   */
  public static final class TextSearchStub
      extends io.grpc.stub.AbstractAsyncStub<TextSearchStub> {
    private TextSearchStub(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      super(channel, callOptions);
    }

    @java.lang.Override
    protected TextSearchStub build(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      return new TextSearchStub(channel, callOptions);
    }

    /**
     * <pre>
     * Stores a document and indexes it; returns its new identifier.
     * </pre>
     */
    public void uploadDocument(textsearch.rpc.UploadDocumentRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.UploadDocumentResponse> responseObserver) {
      io.grpc.stub.ClientCalls.asyncUnaryCall(
          getChannel().newCall(getUploadDocumentMethod(), getCallOptions()), request, responseObserver);
    }

    /**
     * <pre>
     * Marks a document as deleted; it disappears from searches and retrieval.
     * </pre>
     */
    public void deleteDocument(textsearch.rpc.DeleteDocumentRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.DeleteDocumentResponse> responseObserver) {
      io.grpc.stub.ClientCalls.asyncUnaryCall(
          getChannel().newCall(getDeleteDocumentMethod(), getCallOptions()), request, responseObserver);
    }

    /**
     * <pre>
     * Ranked conjunctive (AND) keyword search.
     * </pre>
     */
    public void search(textsearch.rpc.SearchRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.SearchResponse> responseObserver) {
      io.grpc.stub.ClientCalls.asyncUnaryCall(
          getChannel().newCall(getSearchMethod(), getCallOptions()), request, responseObserver);
    }

    /**
     * <pre>
     * Returns the full text of a document.
     * </pre>
     */
    public void getDocument(textsearch.rpc.GetDocumentRequest request,
        io.grpc.stub.StreamObserver<textsearch.rpc.GetDocumentResponse> responseObserver) {
      io.grpc.stub.ClientCalls.asyncUnaryCall(
          getChannel().newCall(getGetDocumentMethod(), getCallOptions()), request, responseObserver);
    }
  }

  /**
   * A stub to allow clients to do synchronous rpc calls to service TextSearch.
   */
  public static final class TextSearchBlockingV2Stub
      extends io.grpc.stub.AbstractBlockingStub<TextSearchBlockingV2Stub> {
    private TextSearchBlockingV2Stub(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      super(channel, callOptions);
    }

    @java.lang.Override
    protected TextSearchBlockingV2Stub build(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      return new TextSearchBlockingV2Stub(channel, callOptions);
    }

    /**
     * <pre>
     * Stores a document and indexes it; returns its new identifier.
     * </pre>
     */
    public textsearch.rpc.UploadDocumentResponse uploadDocument(textsearch.rpc.UploadDocumentRequest request) throws io.grpc.StatusException {
      return io.grpc.stub.ClientCalls.blockingV2UnaryCall(
          getChannel(), getUploadDocumentMethod(), getCallOptions(), request);
    }

    /**
     * <pre>
     * Marks a document as deleted; it disappears from searches and retrieval.
     * </pre>
     */
    public textsearch.rpc.DeleteDocumentResponse deleteDocument(textsearch.rpc.DeleteDocumentRequest request) throws io.grpc.StatusException {
      return io.grpc.stub.ClientCalls.blockingV2UnaryCall(
          getChannel(), getDeleteDocumentMethod(), getCallOptions(), request);
    }

    /**
     * <pre>
     * Ranked conjunctive (AND) keyword search.
     * </pre>
     */
    public textsearch.rpc.SearchResponse search(textsearch.rpc.SearchRequest request) throws io.grpc.StatusException {
      return io.grpc.stub.ClientCalls.blockingV2UnaryCall(
          getChannel(), getSearchMethod(), getCallOptions(), request);
    }

    /**
     * <pre>
     * Returns the full text of a document.
     * </pre>
     */
    public textsearch.rpc.GetDocumentResponse getDocument(textsearch.rpc.GetDocumentRequest request) throws io.grpc.StatusException {
      return io.grpc.stub.ClientCalls.blockingV2UnaryCall(
          getChannel(), getGetDocumentMethod(), getCallOptions(), request);
    }
  }

  /**
   * A stub to allow clients to do limited synchronous rpc calls to service TextSearch.
   */
  public static final class TextSearchBlockingStub
      extends io.grpc.stub.AbstractBlockingStub<TextSearchBlockingStub> {
    private TextSearchBlockingStub(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      super(channel, callOptions);
    }

    @java.lang.Override
    protected TextSearchBlockingStub build(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      return new TextSearchBlockingStub(channel, callOptions);
    }

    /**
     * <pre>
     * Stores a document and indexes it; returns its new identifier.
     * </pre>
     */
    public textsearch.rpc.UploadDocumentResponse uploadDocument(textsearch.rpc.UploadDocumentRequest request) {
      return io.grpc.stub.ClientCalls.blockingUnaryCall(
          getChannel(), getUploadDocumentMethod(), getCallOptions(), request);
    }

    /**
     * <pre>
     * Marks a document as deleted; it disappears from searches and retrieval.
     * </pre>
     */
    public textsearch.rpc.DeleteDocumentResponse deleteDocument(textsearch.rpc.DeleteDocumentRequest request) {
      return io.grpc.stub.ClientCalls.blockingUnaryCall(
          getChannel(), getDeleteDocumentMethod(), getCallOptions(), request);
    }

    /**
     * <pre>
     * Ranked conjunctive (AND) keyword search.
     * </pre>
     */
    public textsearch.rpc.SearchResponse search(textsearch.rpc.SearchRequest request) {
      return io.grpc.stub.ClientCalls.blockingUnaryCall(
          getChannel(), getSearchMethod(), getCallOptions(), request);
    }

    /**
     * <pre>
     * Returns the full text of a document.
     * </pre>
     */
    public textsearch.rpc.GetDocumentResponse getDocument(textsearch.rpc.GetDocumentRequest request) {
      return io.grpc.stub.ClientCalls.blockingUnaryCall(
          getChannel(), getGetDocumentMethod(), getCallOptions(), request);
    }
  }

  /**
   * A stub to allow clients to do ListenableFuture-style rpc calls to service TextSearch.
   */
  public static final class TextSearchFutureStub
      extends io.grpc.stub.AbstractFutureStub<TextSearchFutureStub> {
    private TextSearchFutureStub(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      super(channel, callOptions);
    }

    @java.lang.Override
    protected TextSearchFutureStub build(
        io.grpc.Channel channel, io.grpc.CallOptions callOptions) {
      return new TextSearchFutureStub(channel, callOptions);
    }

    /**
     * <pre>
     * Stores a document and indexes it; returns its new identifier.
     * </pre>
     */
    public com.google.common.util.concurrent.ListenableFuture<textsearch.rpc.UploadDocumentResponse> uploadDocument(
        textsearch.rpc.UploadDocumentRequest request) {
      return io.grpc.stub.ClientCalls.futureUnaryCall(
          getChannel().newCall(getUploadDocumentMethod(), getCallOptions()), request);
    }

    /**
     * <pre>
     * Marks a document as deleted; it disappears from searches and retrieval.
     * </pre>
     */
    public com.google.common.util.concurrent.ListenableFuture<textsearch.rpc.DeleteDocumentResponse> deleteDocument(
        textsearch.rpc.DeleteDocumentRequest request) {
      return io.grpc.stub.ClientCalls.futureUnaryCall(
          getChannel().newCall(getDeleteDocumentMethod(), getCallOptions()), request);
    }

    /**
     * <pre>
     * Ranked conjunctive (AND) keyword search.
     * </pre>
     */
    public com.google.common.util.concurrent.ListenableFuture<textsearch.rpc.SearchResponse> search(
        textsearch.rpc.SearchRequest request) {
      return io.grpc.stub.ClientCalls.futureUnaryCall(
          getChannel().newCall(getSearchMethod(), getCallOptions()), request);
    }

    /**
     * <pre>
     * Returns the full text of a document.
     * </pre>
     */
    public com.google.common.util.concurrent.ListenableFuture<textsearch.rpc.GetDocumentResponse> getDocument(
        textsearch.rpc.GetDocumentRequest request) {
      return io.grpc.stub.ClientCalls.futureUnaryCall(
          getChannel().newCall(getGetDocumentMethod(), getCallOptions()), request);
    }
  }

  private static final int METHODID_UPLOAD_DOCUMENT = 0;
  private static final int METHODID_DELETE_DOCUMENT = 1;
  private static final int METHODID_SEARCH = 2;
  private static final int METHODID_GET_DOCUMENT = 3;

  private static final class MethodHandlers<Req, Resp> implements
      io.grpc.stub.ServerCalls.UnaryMethod<Req, Resp>,
      io.grpc.stub.ServerCalls.ServerStreamingMethod<Req, Resp>,
      io.grpc.stub.ServerCalls.ClientStreamingMethod<Req, Resp>,
      io.grpc.stub.ServerCalls.BidiStreamingMethod<Req, Resp> {
    private final AsyncService serviceImpl;
    private final int methodId;

    MethodHandlers(AsyncService serviceImpl, int methodId) {
      this.serviceImpl = serviceImpl;
      this.methodId = methodId;
    }

    @java.lang.Override
    @java.lang.SuppressWarnings("unchecked")
    public void invoke(Req request, io.grpc.stub.StreamObserver<Resp> responseObserver) {
      switch (methodId) {
        case METHODID_UPLOAD_DOCUMENT:
          serviceImpl.uploadDocument((textsearch.rpc.UploadDocumentRequest) request,
              (io.grpc.stub.StreamObserver<textsearch.rpc.UploadDocumentResponse>) responseObserver);
          break;
        case METHODID_DELETE_DOCUMENT:
          serviceImpl.deleteDocument((textsearch.rpc.DeleteDocumentRequest) request,
              (io.grpc.stub.StreamObserver<textsearch.rpc.DeleteDocumentResponse>) responseObserver);
          break;
        case METHODID_SEARCH:
          serviceImpl.search((textsearch.rpc.SearchRequest) request,
              (io.grpc.stub.StreamObserver<textsearch.rpc.SearchResponse>) responseObserver);
          break;
        case METHODID_GET_DOCUMENT:
          serviceImpl.getDocument((textsearch.rpc.GetDocumentRequest) request,
              (io.grpc.stub.StreamObserver<textsearch.rpc.GetDocumentResponse>) responseObserver);
          break;
        default:
          throw new AssertionError();
      }
    }

    @java.lang.Override
    @java.lang.SuppressWarnings("unchecked")
    public io.grpc.stub.StreamObserver<Req> invoke(
        io.grpc.stub.StreamObserver<Resp> responseObserver) {
      switch (methodId) {
        default:
          throw new AssertionError();
      }
    }
  }

  public static final io.grpc.ServerServiceDefinition bindService(AsyncService service) {
    return io.grpc.ServerServiceDefinition.builder(getServiceDescriptor())
        .addMethod(
          getUploadDocumentMethod(),
          io.grpc.stub.ServerCalls.asyncUnaryCall(
            new MethodHandlers<
              textsearch.rpc.UploadDocumentRequest,
              textsearch.rpc.UploadDocumentResponse>(
                service, METHODID_UPLOAD_DOCUMENT)))
        .addMethod(
          getDeleteDocumentMethod(),
          io.grpc.stub.ServerCalls.asyncUnaryCall(
            new MethodHandlers<
              textsearch.rpc.DeleteDocumentRequest,
              textsearch.rpc.DeleteDocumentResponse>(
                service, METHODID_DELETE_DOCUMENT)))
        .addMethod(
          getSearchMethod(),
          io.grpc.stub.ServerCalls.asyncUnaryCall(
            new MethodHandlers<
              textsearch.rpc.SearchRequest,
              textsearch.rpc.SearchResponse>(
                service, METHODID_SEARCH)))
        .addMethod(
          getGetDocumentMethod(),
          io.grpc.stub.ServerCalls.asyncUnaryCall(
            new MethodHandlers<
              textsearch.rpc.GetDocumentRequest,
              textsearch.rpc.GetDocumentResponse>(
                service, METHODID_GET_DOCUMENT)))
        .build();
  }

  private static abstract class TextSearchBaseDescriptorSupplier
      implements io.grpc.protobuf.ProtoFileDescriptorSupplier, io.grpc.protobuf.ProtoServiceDescriptorSupplier {
    TextSearchBaseDescriptorSupplier() {}

    @java.lang.Override
    public com.google.protobuf.Descriptors.FileDescriptor getFileDescriptor() {
      return textsearch.rpc.TextSearchProto.getDescriptor();
    }

    @java.lang.Override
    public com.google.protobuf.Descriptors.ServiceDescriptor getServiceDescriptor() {
      return getFileDescriptor().findServiceByName("TextSearch");
    }
  }

  private static final class TextSearchFileDescriptorSupplier
      extends TextSearchBaseDescriptorSupplier {
    TextSearchFileDescriptorSupplier() {}
  }

  private static final class TextSearchMethodDescriptorSupplier
      extends TextSearchBaseDescriptorSupplier
      implements io.grpc.protobuf.ProtoMethodDescriptorSupplier {
    private final java.lang.String methodName;

    TextSearchMethodDescriptorSupplier(java.lang.String methodName) {
      this.methodName = methodName;
    }

    @java.lang.Override
    public com.google.protobuf.Descriptors.MethodDescriptor getMethodDescriptor() {
      return getServiceDescriptor().findMethodByName(methodName);
    }
  }

  private static volatile io.grpc.ServiceDescriptor serviceDescriptor;

  public static io.grpc.ServiceDescriptor getServiceDescriptor() {
    io.grpc.ServiceDescriptor result = serviceDescriptor;
    if (result == null) {
      synchronized (TextSearchGrpc.class) {
        result = serviceDescriptor;
        if (result == null) {
          serviceDescriptor = result = io.grpc.ServiceDescriptor.newBuilder(SERVICE_NAME)
              .setSchemaDescriptor(new TextSearchFileDescriptorSupplier())
              .addMethod(getUploadDocumentMethod())
              .addMethod(getDeleteDocumentMethod())
              .addMethod(getSearchMethod())
              .addMethod(getGetDocumentMethod())
              .build();
        }
      }
    }
    return result;
  }
}
