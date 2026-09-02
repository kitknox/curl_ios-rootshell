// swift-tools-version: 5.9
import PackageDescription

let package = Package(
    name: "curl_ios-rootshell",
    platforms: [
        .iOS(.v14),
        .macCatalyst(.v14),
        .visionOS(.v1),
    ],
    products: [
        .library(name: "curl_ios", targets: ["curl_ios"]),
    ],
    targets: [
        .binaryTarget(
            name: "curl_ios",
            url: "https://github.com/kitknox/curl_ios-rootshell/releases/download/v0.2.0/curl_ios.xcframework.zip",
            checksum: "2e67e3b9e0024aa23a55d5b95f067b1c76f9184670bbd4d28289de5bf388322f"
        ),
    ]
)
