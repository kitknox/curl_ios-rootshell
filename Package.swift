// swift-tools-version: 6.2
import PackageDescription

let package = Package(
    name: "curl_ios-rootshell",
    platforms: [
        .iOS(.v18),
        .macCatalyst(.v18),
        .visionOS(.v26),
    ],
    products: [
        .library(name: "curl_ios", targets: ["curl_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "curl_ios",
            url: "https://github.com/kitknox/curl_ios-rootshell/releases/download/v0.2.3/curl_ios.xcframework.zip",
            checksum: "c887885b3c9e54572f2dc07832c1dad3537c21acc6ee03e8be4f1265fd07fb5f"
        ),
    ]
)
