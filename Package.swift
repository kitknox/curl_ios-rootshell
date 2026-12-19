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
            url: "https://github.com/kitknox/curl_ios-rootshell/releases/download/v0.2.4/curl_ios.xcframework.zip",
            checksum: "39bfb61c3f1c7b5a540ad77ee0d2c96f6966a46147886160a93811f56864c5ec"
        ),
    ]
)
